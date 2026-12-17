#pragma once

#include <cstdint>

namespace guardian::voice {

enum class ResourceLoad { Normal, Elevated, High, Critical };

struct ResourceActions {
    bool reduce_background_work;
    bool accept_new_voice_session;
    bool cancel_voice_session;
};

// Feed severities classified by the board adapter using measured thresholds.
// Escalate immediately. Downshift only if every sample during the recovery
// window is at or below the current candidate.
class ResourcePolicy {
public:
    explicit ResourcePolicy(std::uint64_t recovery_ms) : recovery_ms_(recovery_ms) {}

    ResourceLoad load() const { return load_; }

    void sample(ResourceLoad observed, std::uint64_t now) {
        if (observed >= load_) {
            load_ = observed;
            recovering_ = false;
        } else if (!recovering_ || observed > candidate_) {
            candidate_ = observed;
            since_ = now;
            recovering_ = true;
        }
        if (recovering_ && now >= since_ && now - since_ >= recovery_ms_) {
            load_ = candidate_;
            recovering_ = false;
        }
    }

    ResourceActions actions() const {
        return {load_ >= ResourceLoad::Elevated, load_ < ResourceLoad::High,
                load_ == ResourceLoad::Critical};
    }

private:
    std::uint64_t recovery_ms_;
    ResourceLoad load_ = ResourceLoad::Normal;
    ResourceLoad candidate_ = ResourceLoad::Normal;
    std::uint64_t since_ = 0;
    bool recovering_ = false;
};

}  // namespace guardian::voice
