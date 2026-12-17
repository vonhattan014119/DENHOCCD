#pragma once

#include <algorithm>
#include <cstdint>
#include <limits>

namespace guardian::voice {

enum class VoiceState {
    Disabled, Idle, Connecting, Listening, Processing, ExecutingCommand,
    Speaking, Interrupted, Cleanup, Offline, Error, Recovering, ResourceLimited
};

enum class VoiceEvent {
    Connected, SpeechStarted, UtteranceEnded, CaptureStopped, CommandRequested, CommandCompleted,
    ResponseReady, PlaybackDrained, ResourcesReleased, Fault
};

struct VoiceTiming {
    std::uint32_t connect_ms = 10000;
    std::uint32_t first_speech_ms = 15000;
    std::uint32_t follow_up_ms = 15000;
    std::uint32_t capture_ms = 30000;
    std::uint32_t process_ms = 30000;
    std::uint32_t command_ms = 5000;
    std::uint32_t playback_ms = 60000;
    std::uint32_t speaker_tail_ms = 300;
};

// Single owner, monotonic milliseconds. Apply each state change to the ports
// before dispatching another event. Cleanup/Interrupted revoke both audio
// permissions. Acknowledge release only after capture, TX, playback and all
// associated buffers are stopped, flushed or invalidated.
class VoiceSession {
public:
    explicit VoiceSession(VoiceTiming timing = {}) : timing_(timing) {}

    VoiceState state() const { return state_; }
    std::uint64_t token() const { return token_; }
    bool capture_allowed() const { return state_ == VoiceState::Listening; }
    bool assistant_playback_allowed() const { return state_ == VoiceState::Speaking; }

    void set_enabled(bool enabled) {
        enabled_ = enabled;
        reconcile();
    }

    void set_online(bool online) {
        online_ = online;
        reconcile();
    }

    // High prevents new sessions. Critical also cancels an active session.
    void set_load(bool high, bool critical) {
        high_ = high || critical;
        critical_ = critical;
        reconcile();
    }

    // Assert before any local warning begins playing. A warning that
    // interrupts a conversation ends its session. Local playback may start
    // only after the driver confirms voice capture/playback have stopped.
    void set_local_audio(bool active) {
        local_audio_ = active;
        reconcile();
    }

    bool touch(std::uint64_t now) {
        tick(now);
        if (state_ == VoiceState::Idle && session_available()) {
            enter(VoiceState::Connecting, now, timing_.connect_ms);
            return true;
        }
        if (state_ == VoiceState::Speaking) {
            begin_cleanup(VoiceState::Interrupted, Resume::Listen);
            return true;
        }
        return false;
    }

    void cancel() {
        if (active() || waiting_for_release()) {
            begin_cleanup(VoiceState::Cleanup, Resume::None);
        }
    }

    void tick(std::uint64_t now) {
        if (!has_deadline_ || now < deadline_) {
            return;
        }
        if (state_ == VoiceState::Recovering) {
            if (session_available()) {
                start_listening(now, timing_.follow_up_ms);
            } else {
                begin_cleanup(VoiceState::Cleanup, Resume::None);
            }
        } else if (state_ == VoiceState::Listening && heard_speech_) {
            enter(VoiceState::Processing, now, timing_.process_ms);
        } else {
            const bool idle_capture = state_ == VoiceState::Listening;
            begin_cleanup(VoiceState::Cleanup, idle_capture ? Resume::None : Resume::Error);
        }
    }

    // Each async operation must echo the token from the state that started
    // it. Late events from a previous turn or phase cannot reopen audio.
    bool event(VoiceEvent event, std::uint64_t token, std::uint64_t now) {
        tick(now);
        if (token != token_) {
            return false;
        }
        if (waiting_for_release()) {
            if (event != VoiceEvent::ResourcesReleased) {
                return false;
            }
            if (resume_ == Resume::Listen && session_available()) {
                enter(VoiceState::Recovering, now, timing_.speaker_tail_ms);
            } else {
                enter(resume_ == Resume::Error && session_available() ? VoiceState::Error : resting());
            }
            return true;
        }
        if (event == VoiceEvent::Fault && active()) {
            begin_cleanup(VoiceState::Cleanup, Resume::Error);
            return true;
        }
        switch (state_) {
            case VoiceState::Connecting:
                if (event == VoiceEvent::Connected) {
                    start_listening(now, timing_.first_speech_ms);
                    return true;
                }
                break;
            case VoiceState::Listening:
                if (event == VoiceEvent::SpeechStarted && !heard_speech_) {
                    heard_speech_ = true;
                    deadline_ = capture_deadline_;
                    return true;
                }
                if (event == VoiceEvent::UtteranceEnded && heard_speech_) {
                    enter(VoiceState::Processing, now, timing_.process_ms);
                    return true;
                }
                break;
            case VoiceState::Processing:
                if (event == VoiceEvent::CaptureStopped && !capture_stopped_) {
                    capture_stopped_ = true;
                    return true;
                }
                if (!capture_stopped_) {
                    return false;
                }
                if (event == VoiceEvent::CommandRequested) {
                    enter(VoiceState::ExecutingCommand, now, timing_.command_ms);
                    return true;
                }
                if (event == VoiceEvent::ResponseReady) {
                    enter(VoiceState::Speaking, now, timing_.playback_ms);
                    return true;
                }
                break;
            case VoiceState::ExecutingCommand:
                if (event == VoiceEvent::CommandCompleted) {
                    enter(VoiceState::Processing, now, timing_.process_ms);
                    return true;
                }
                break;
            case VoiceState::Speaking:
                if (event == VoiceEvent::PlaybackDrained) {
                    begin_cleanup(VoiceState::Cleanup, Resume::Listen);
                    return true;
                }
                break;
            default:
                break;
        }
        return false;
    }

    void reset_error() {
        if (state_ == VoiceState::Error) {
            enter(resting());
        }
    }

private:
    enum class Resume { None, Listen, Error };

    VoiceState resting() const {
        if (!enabled_) return VoiceState::Disabled;
        if (!online_) return VoiceState::Offline;
        if (high_) return VoiceState::ResourceLimited;
        return VoiceState::Idle;
    }

    bool session_available() const { return enabled_ && online_ && !critical_ && !local_audio_; }
    bool waiting_for_release() const {
        return state_ == VoiceState::Cleanup || state_ == VoiceState::Interrupted;
    }

    bool active() const {
        switch (state_) {
            case VoiceState::Connecting:
            case VoiceState::Listening:
            case VoiceState::Processing:
            case VoiceState::ExecutingCommand:
            case VoiceState::Speaking:
            case VoiceState::Recovering:
                return true;
            default:
                return false;
        }
    }

    void reconcile() {
        if (waiting_for_release()) {
            if (!session_available()) resume_ = Resume::None;
        } else if (active()) {
            if (!session_available()) begin_cleanup(VoiceState::Cleanup, Resume::None);
        } else if (state_ != VoiceState::Error || resting() != VoiceState::Idle) {
            enter(resting());
        }
    }

    void begin_cleanup(VoiceState state, Resume resume) {
        resume_ = resume;
        if (!waiting_for_release()) enter(state);
    }

    void enter(VoiceState state) {
        if (state_ != state) {
            state_ = state;
            ++token_;
        }
        has_deadline_ = false;
        heard_speech_ = false;
    }

    void enter(VoiceState state, std::uint64_t now, std::uint32_t duration) {
        enter(state);
        set_deadline(now, duration);
    }

    void start_listening(std::uint64_t now, std::uint32_t speech_wait) {
        capture_stopped_ = false;
        enter(VoiceState::Listening, now, timing_.capture_ms);
        capture_deadline_ = deadline_;
        set_deadline(now, std::min(speech_wait, timing_.capture_ms));
    }

    void set_deadline(std::uint64_t now, std::uint32_t duration) {
        constexpr auto max = std::numeric_limits<std::uint64_t>::max();
        has_deadline_ = true;
        deadline_ = now > max - duration ? max : now + duration;
    }

    VoiceTiming timing_;
    VoiceState state_ = VoiceState::Disabled;
    Resume resume_ = Resume::None;
    std::uint64_t token_ = 0;
    std::uint64_t deadline_ = 0;
    std::uint64_t capture_deadline_ = 0;
    bool has_deadline_ = false;
    bool heard_speech_ = false;
    bool capture_stopped_ = false;
    bool enabled_ = false;
    bool online_ = false;
    bool high_ = false;
    bool critical_ = false;
    bool local_audio_ = false;
};

}  // namespace guardian::voice
