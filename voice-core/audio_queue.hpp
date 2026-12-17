#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>

namespace guardian::voice {

enum class AudioPriority : std::uint8_t {
    Critical, Posture, System, Confirmation, Assistant, Count
};

struct AudioRequest {
    AudioPriority priority;
    std::uint32_t id;
};

// One owner task must serialize calls. IDs identify assets or streams owned
// by the caller. A Full result leaves ownership with the caller.
class AudioQueue {
public:
    enum class Submit { Accepted, Full, Invalid };
    static constexpr std::size_t capacity_per_priority = 4;

    Submit enqueue(AudioRequest request) {
        const auto index = rank(request.priority);
        if (index >= queues_.size()) {
            return Submit::Invalid;
        }
        auto& queue = queues_[index];
        if (queue.size == capacity_per_priority) {
            return Submit::Full;
        }
        queue.items[(queue.head + queue.size) % capacity_per_priority] = request.id;
        ++queue.size;
        return Submit::Accepted;
    }

    // Call only with playback idle. A second call while active grants nothing.
    std::optional<AudioRequest> start_next() {
        if (active_) {
            return std::nullopt;
        }
        for (std::size_t index = 0; index < queues_.size(); ++index) {
            if (interrupted_posture_ && index == rank(AudioPriority::Posture)) {
                active_ = interrupted_posture_;
                interrupted_posture_.reset();
                return active_;
            }
            auto& queue = queues_[index];
            if (queue.size != 0) {
                active_ = AudioRequest{static_cast<AudioPriority>(index), queue.items[queue.head]};
                queue.head = (queue.head + 1) % capacity_per_priority;
                --queue.size;
                return active_;
            }
        }
        return std::nullopt;
    }

    bool should_preempt() const {
        if (!active_) {
            return false;
        }
        for (std::size_t index = 0; index < rank(active_->priority); ++index) {
            if (queues_[index].size != 0) {
                return true;
            }
        }
        return false;
    }

    // Call after the driver acknowledges stop and drains the old playback.
    // A posture alert interrupted by a critical alert restarts from the beginning.
    // The return value lets the owner release or report interrupted resources.
    std::optional<AudioRequest> acknowledge_preemption() {
        if (!should_preempt()) {
            return std::nullopt;
        }
        auto stopped = active_;
        if (stopped->priority == AudioPriority::Posture) {
            interrupted_posture_ = stopped;
        }
        active_.reset();
        return stopped;
    }

    // Call once for the current playback after its terminal driver event.
    void finish() { active_.reset(); }

    // Call after the driver stops current Assistant playback, if any.
    void cancel_assistant() {
        queues_[rank(AudioPriority::Assistant)] = {};
        if (active_ && active_->priority == AudioPriority::Assistant) {
            active_.reset();
        }
    }

private:
    static constexpr std::size_t rank(AudioPriority priority) {
        return static_cast<std::size_t>(priority);
    }

    struct Queue {
        std::array<std::uint32_t, capacity_per_priority> items{};
        std::size_t head = 0;
        std::size_t size = 0;
    };

    std::array<Queue, static_cast<std::size_t>(AudioPriority::Count)> queues_{};
    std::optional<AudioRequest> active_;
    std::optional<AudioRequest> interrupted_posture_;
};

}  // namespace guardian::voice
