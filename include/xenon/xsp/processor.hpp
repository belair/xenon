#pragma once

#include "xenon/atx/protocol.hpp"
#include "xenon/cp/software_response.hpp"

#include <atomic>

namespace xenon::xsp {

class Processor final {
public:
    [[nodiscard]] cp::ProcessorResult execute(const atx::Request& request);
    [[nodiscard]] bool is_initialized() const noexcept;
    [[nodiscard]] bool is_running() const noexcept;

private:
    std::atomic_bool initialized_{false};
    std::atomic_bool running_{true};
};

} // namespace xenon::xsp
