#include "xenon/xsp/processor.hpp"

#include <mutex>

namespace xenon::xsp {

cp::ProcessorResult Processor::execute(const atx::Request& request) {
    const std::lock_guard lock{state_mutex_};

    if (!running_) {
        return {false, {}, {"processor_stopped", "XSP is shut down"}};
    }

    switch (request.operation) {
        case atx::Operation::initialize:
            initialized_ = true;
            return {true, "XSP initialized", {}};

        case atx::Operation::process:
            if (!initialized_) {
                return {false, {}, {"not_initialized", "XSP must be initialized before processing"}};
            }
            // The core pipeline remains domain-neutral until Xenon's first
            // application operations are specified. This validates the full
            // ATX request/ATX SR path without introducing command behavior.
            return {true, request.payload, {}};

        case atx::Operation::health_check:
            return {true, initialized_ ? "ready" : "not_initialized", {}};

        case atx::Operation::shutdown:
            running_ = false;
            return {true, "XSP stopped", {}};

        case atx::Operation::response:
        case atx::Operation::error:
            return {false, {}, {"invalid_direction", "Response protocol operations cannot be submitted as requests"}};
    }

    return {false, {}, {"unknown_operation", "ATX operation is not recognized"}};
}

bool Processor::is_initialized() const {
    const std::lock_guard lock{state_mutex_};
    return initialized_;
}

bool Processor::is_running() const {
    const std::lock_guard lock{state_mutex_};
    return running_;
}

} // namespace xenon::xsp
