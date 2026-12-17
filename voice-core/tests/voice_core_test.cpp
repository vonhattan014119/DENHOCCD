#include "../audio_queue.hpp"
#include "../command_validation.hpp"
#include "session_tests.hpp"

#include <cassert>
#include <iostream>
#include <limits>

using namespace guardian::voice;

void test_priority_and_fifo() {
    AudioQueue queue;
    assert(!queue.start_next());
    assert(!queue.should_preempt());
    assert(!queue.acknowledge_preemption());
    assert(queue.enqueue({AudioPriority::Count, 99}) == AudioQueue::Submit::Invalid);

    assert(queue.enqueue({AudioPriority::Assistant, 5}) == AudioQueue::Submit::Accepted);
    assert(queue.enqueue({AudioPriority::System, 3}) == AudioQueue::Submit::Accepted);
    assert(queue.enqueue({AudioPriority::Confirmation, 4}) == AudioQueue::Submit::Accepted);
    assert(queue.enqueue({AudioPriority::Posture, 2}) == AudioQueue::Submit::Accepted);
    assert(queue.enqueue({AudioPriority::Critical, 1}) == AudioQueue::Submit::Accepted);
    assert(queue.enqueue({AudioPriority::Critical, 6}) == AudioQueue::Submit::Accepted);

    for (const auto id : {1U, 6U, 2U, 3U, 4U, 5U}) {
        const auto started = queue.start_next();
        assert(started && started->id == id);
        assert(!queue.start_next());
        assert(!queue.should_preempt());
        queue.finish();
    }
    assert(!queue.start_next());
}

void test_preemption_and_backpressure() {
    AudioQueue queue;
    assert(queue.enqueue({AudioPriority::Assistant, 10}) == AudioQueue::Submit::Accepted);
    const auto assistant = queue.start_next();
    assert(assistant && assistant->id == 10);
    for (std::uint32_t id = 11; id < 15; ++id) {
        assert(queue.enqueue({AudioPriority::Assistant, id}) == AudioQueue::Submit::Accepted);
    }
    assert(queue.enqueue({AudioPriority::Assistant, 15}) == AudioQueue::Submit::Full);
    assert(queue.enqueue({AudioPriority::Posture, 20}) == AudioQueue::Submit::Accepted);
    assert(queue.should_preempt());
    assert(!queue.start_next());
    const auto stopped_assistant = queue.acknowledge_preemption();
    assert(stopped_assistant && stopped_assistant->id == 10);
    queue.cancel_assistant();
    const auto posture = queue.start_next();
    assert(posture && posture->id == 20);

    for (std::uint32_t id = 21; id < 25; ++id) {
        assert(queue.enqueue({AudioPriority::Posture, id}) == AudioQueue::Submit::Accepted);
    }
    assert(queue.enqueue({AudioPriority::Posture, 25}) == AudioQueue::Submit::Full);
    assert(queue.enqueue({AudioPriority::Critical, 30}) == AudioQueue::Submit::Accepted);
    const auto stopped_posture = queue.acknowledge_preemption();
    assert(stopped_posture && stopped_posture->id == 20);
    const auto critical = queue.start_next();
    assert(critical && critical->id == 30);
    queue.finish();
    for (std::uint32_t id = 20; id < 25; ++id) {
        const auto started = queue.start_next();
        assert(started && started->id == id);
        queue.finish();
    }
    assert(!queue.start_next());
}

void test_cancel_active_assistant() {
    AudioQueue queue;
    assert(queue.enqueue({AudioPriority::Assistant, 1}) == AudioQueue::Submit::Accepted);
    assert(queue.start_next().has_value());
    assert(queue.enqueue({AudioPriority::Assistant, 2}) == AudioQueue::Submit::Accepted);
    assert(queue.enqueue({AudioPriority::Confirmation, 3}) == AudioQueue::Submit::Accepted);
    queue.cancel_assistant();
    const auto confirmation = queue.start_next();
    assert(confirmation && confirmation->id == 3);
    queue.finish();
    assert(!queue.start_next());
}

void test_command_validation() {
    // Host fixture only. Real limits must come from the Guardian controller.
    const Limits limits{{10, 85}, {0, 100}, {100, 750}};
    assert(validate({Action::SetBrightnessPercent, 70}, limits) == Validation::Accepted);
    assert(validate({Action::SetBrightnessPercent, 10}, limits) == Validation::Accepted);
    assert(validate({Action::SetBrightnessPercent, 85}, limits) == Validation::Accepted);
    assert(validate({Action::SetBrightnessPercent, 9}, limits) == Validation::OutOfRange);
    assert(validate({Action::SetBrightnessPercent, 86}, limits) == Validation::OutOfRange);
    assert(validate({Action::SetBrightnessPercent, {}}, limits) == Validation::MissingValue);
    assert(validate({Action::SetTargetLux, 500}, limits) == Validation::Accepted);
    assert(validate({Action::SetTargetLux, std::numeric_limits<int>::max()}, limits) == Validation::OutOfRange);
    assert(validate({Action::SetVolumePercent, -1}, limits) == Validation::OutOfRange);
    assert(validate({Action::SetVolumePercent, 100}, limits) == Validation::Accepted);
    assert(validate({Action::SetVolumePercent, 101}, limits) == Validation::OutOfRange);
    assert(validate({Action::ReadDistance, 10}, limits) == Validation::UnexpectedValue);
    assert(validate({Action::ReadAmbientLux, {}}, limits) == Validation::Accepted);
    assert(validate({Action::LampOff, {}}, limits) == Validation::Accepted);
    assert(validate({static_cast<Action>(255), {}}, limits) == Validation::UnknownAction);
}

int main() {
    test_priority_and_fifo();
    test_preemption_and_backpressure();
    test_cancel_active_assistant();
    test_command_validation();
    test::test_turns();
    test::test_cancellations_and_timeouts();
    test::test_load();
    test::test_repeated_turns();
    std::cout << "8 host test groups passed (including 10000 simulated turns)\n";
}
