#pragma once

#include "xenon/atx/protocol.hpp"
#include "xenon/cp/software_response.hpp"

#include <mutex>

namespace xenon::xsp {

class Processor final {
public:
    [[nodiscard]] cp::ProcessorResult execute(const atx::Request& request);
    [[nodiscard]] bool is_initialized() const;
    [[nodiscard]] bool is_running() const;

private:
    // Serialize lifecycle transitions with operation execution. In particular,
    // shutdown cannot race with a request that has already passed the running check.
    mutable std::mutex state_mutex_;
    bool initialized_{false};
    bool running_{true};
};

} // namespace xenon::xsp
