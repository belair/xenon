#pragma once

#include "xenon/Atlanta/ATX/Request.hpp"
#include "xenon/XSP/Hach/ProcessorResult.hpp"

#include <chrono>
#include <mutex>

namespace xenon::hach {

class Processor final {
public:
    [[nodiscard]] ProcessorResult execute(const atx::Request& request);

    [[nodiscard]] bool is_running() const;

private:
    enum class State {
        cold,
        running,
        stopped
    };

    mutable std::mutex mutex_;
    State state_{State::cold};
    std::chrono::steady_clock::time_point started_at_{};
};

}
