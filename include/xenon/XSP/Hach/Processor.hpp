#pragma once

#include "xenon/XSP/CP/SoftwareResponse.hpp"

#include <mutex>

namespace xenon::hach {

class Processor final {
public:
    [[nodiscard]] cp::ProcessorResult execute(const atx::Request& request);
    [[nodiscard]] bool is_running() const;

private:
    mutable std::mutex mutex_;
    bool initialized_{false};
    bool running_{true};
};

} // namespace xenon::hach
