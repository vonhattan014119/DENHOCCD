#pragma once

#include <cstdint>
#include <optional>

namespace guardian::voice {

enum class Action : std::uint8_t {
    LampOn, LampOff, SetBrightnessPercent, SetTargetLux, AutoOn, AutoOff,
    SetVolumePercent, ReadDistance, ReadAmbientLux, ReadConnection
};

struct Command {
    Action action;
    std::optional<int> value;
};

struct Range {
    int min;
    int max;

    bool contains(int value) const { return min <= value && value <= max; }
};

struct Limits {
    Range brightness_percent;
    Range volume_percent;
    Range target_lux;
};

enum class Validation { Accepted, UnknownAction, MissingValue, UnexpectedValue, OutOfRange };

// Use only after authenticating the request and checking device ownership,
// settings and permissions. The existing controller still owns actuation.
inline Validation validate(Command command, const Limits& limits) {
    std::optional<Range> allowed;
    switch (command.action) {
        case Action::SetBrightnessPercent:
            allowed = limits.brightness_percent;
            break;
        case Action::SetTargetLux:
            allowed = limits.target_lux;
            break;
        case Action::SetVolumePercent:
            allowed = limits.volume_percent;
            break;
        case Action::LampOn:
        case Action::LampOff:
        case Action::AutoOn:
        case Action::AutoOff:
        case Action::ReadDistance:
        case Action::ReadAmbientLux:
        case Action::ReadConnection:
            return command.value ? Validation::UnexpectedValue : Validation::Accepted;
        default:
            return Validation::UnknownAction;
    }

    if (!command.value) {
        return Validation::MissingValue;
    }
    const int value = *command.value;
    if (!allowed->contains(value) || value < 0 ||
        (command.action != Action::SetTargetLux && value > 100)) {
        return Validation::OutOfRange;
    }
    return Validation::Accepted;
}

}  // namespace guardian::voice
