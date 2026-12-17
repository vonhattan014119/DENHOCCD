#pragma once

#include "../resource_policy.hpp"
#include "../voice_session.hpp"

#include <cassert>

namespace guardian::voice::test {

inline bool post(VoiceSession& session, VoiceEvent event, std::uint64_t now) {
    return session.event(event, session.token(), now);
}

inline void open_turn(VoiceSession& session, std::uint64_t now) {
    session.set_online(true);
    session.set_enabled(true);
    assert(session.touch(now));
    assert(!session.capture_allowed());
    assert(post(session, VoiceEvent::Connected, now));
    assert(session.capture_allowed());
}

inline void begin_reply(VoiceSession& session, std::uint64_t now) {
    assert(post(session, VoiceEvent::SpeechStarted, now));
    assert(post(session, VoiceEvent::UtteranceEnded, now));
    assert(!session.capture_allowed());
    assert(!post(session, VoiceEvent::ResponseReady, now));
    assert(post(session, VoiceEvent::CaptureStopped, now));
    assert(post(session, VoiceEvent::ResponseReady, now));
    assert(session.assistant_playback_allowed());
}

inline void test_turns() {
    VoiceSession session;
    assert(!session.touch(0));
    open_turn(session, 1);
    assert(!post(session, VoiceEvent::UtteranceEnded, 3));
    assert(post(session, VoiceEvent::SpeechStarted, 4));
    assert(post(session, VoiceEvent::UtteranceEnded, 6));
    assert(!post(session, VoiceEvent::CommandRequested, 7));
    assert(post(session, VoiceEvent::CaptureStopped, 7));
    assert(post(session, VoiceEvent::CommandRequested, 7));
    assert(session.state() == VoiceState::ExecutingCommand);
    assert(post(session, VoiceEvent::CommandCompleted, 8));
    assert(post(session, VoiceEvent::ResponseReady, 9));
    const auto old_playback = session.token();
    assert(post(session, VoiceEvent::PlaybackDrained, 10));
    assert(!session.capture_allowed() && !session.assistant_playback_allowed());
    assert(!session.event(VoiceEvent::ResourcesReleased, old_playback, 11));
    assert(post(session, VoiceEvent::ResourcesReleased, 11));
    session.tick(310);
    assert(!session.capture_allowed());
    session.tick(311);
    assert(session.capture_allowed());
    begin_reply(session, 312);
    assert(session.touch(313));
    assert(session.state() == VoiceState::Interrupted);
    assert(!session.capture_allowed() && !session.assistant_playback_allowed());
    assert(post(session, VoiceEvent::ResourcesReleased, 314));
    session.tick(614);
    assert(session.capture_allowed());
    session.tick(15614);
    assert(!session.capture_allowed());
    assert(post(session, VoiceEvent::ResourcesReleased, 15615));
    assert(session.state() == VoiceState::Idle);
}

inline void test_cancellations_and_timeouts() {
    VoiceSession session;
    open_turn(session, 1);
    session.set_enabled(false);
    session.set_enabled(true);
    assert(!session.touch(2));
    assert(!session.capture_allowed());
    assert(post(session, VoiceEvent::ResourcesReleased, 3));
    assert(session.state() == VoiceState::Idle);

    open_turn(session, 4);
    begin_reply(session, 5);
    session.set_local_audio(true);
    assert(!session.assistant_playback_allowed());
    assert(post(session, VoiceEvent::ResourcesReleased, 6));
    assert(!session.touch(7));
    session.set_local_audio(false);

    open_turn(session, 8);
    assert(post(session, VoiceEvent::SpeechStarted, 14000));
    session.tick(30008);
    assert(session.state() == VoiceState::Processing);
    assert(!session.capture_allowed());
    assert(!post(session, VoiceEvent::ResponseReady, 60008));
    assert(post(session, VoiceEvent::ResourcesReleased, 60009));
    assert(session.state() == VoiceState::Error);
    session.reset_error();
    open_turn(session, 60010);
    session.set_online(false);
    assert(post(session, VoiceEvent::ResourcesReleased, 60011));
    assert(session.state() == VoiceState::Offline);
}

inline void test_load() {
    ResourcePolicy policy(500);
    VoiceSession session;
    open_turn(session, 0);
    policy.sample(ResourceLoad::Elevated, 100);
    assert(policy.actions().reduce_background_work && policy.actions().accept_new_voice_session);
    policy.sample(ResourceLoad::High, 200);
    session.set_load(!policy.actions().accept_new_voice_session, policy.actions().cancel_voice_session);
    assert(session.capture_allowed());
    policy.sample(ResourceLoad::Critical, 300);
    session.set_load(!policy.actions().accept_new_voice_session, policy.actions().cancel_voice_session);
    assert(!session.capture_allowed());
    assert(post(session, VoiceEvent::ResourcesReleased, 301));
    assert(session.state() == VoiceState::ResourceLimited);
    policy.sample(ResourceLoad::Normal, 400);
    policy.sample(ResourceLoad::Elevated, 700);
    policy.sample(ResourceLoad::Normal, 1199);
    assert(policy.load() == ResourceLoad::Critical);
    policy.sample(ResourceLoad::Normal, 1200);
    assert(policy.load() == ResourceLoad::Elevated);
    policy.sample(ResourceLoad::Normal, 1300);
    policy.sample(ResourceLoad::Normal, 1800);
    assert(policy.load() == ResourceLoad::Normal);
    session.set_load(!policy.actions().accept_new_voice_session, policy.actions().cancel_voice_session);
    assert(session.state() == VoiceState::Idle);
}

inline void test_repeated_turns() {
    VoiceSession session;
    open_turn(session, 0);
    for (std::uint64_t turn = 0; turn < 10000; ++turn) {
        const auto now = 400 * turn + 1;
        begin_reply(session, now);
        assert(post(session, VoiceEvent::PlaybackDrained, now + 1));
        assert(post(session, VoiceEvent::ResourcesReleased, now + 2));
        session.tick(now + 302);
        assert(session.capture_allowed());
    }
    session.cancel();
    assert(post(session, VoiceEvent::ResourcesReleased, 4000001));
    assert(session.state() == VoiceState::Idle);
}

}  // namespace guardian::voice::test
