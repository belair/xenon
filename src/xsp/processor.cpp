#include "xenon/xsp/processor.hpp"

namespace xenon::xsp {

cp::ProcessorResult Processor::execute(const atx::Request& request) {
    if (!running_.load()) {
        return {false, {}, {"processor_stopped", "XSP is shut down"}};
    }

    switch (request.operation) {
        case atx::Operation::initialize:
            initialized_.store(true);
            return {true, "XSP initialized", {}};

        case atx::Operation::process:
            if (!initialized_.load()) {
                return {false, {}, {"not_initialized", "XSP must be initialized before processing"}};
            }
            // The core pipeline is intentionally neutral until domain operations
            // are specified. This proves the ATX request/response path end to end.
            return {true, request.payload, {}};

        case atx::Operation::health_check:
            return {true, initialized_.load() ? "ready" : "not_initialized", {}};

        case atx::Operation::shutdown:
            running_.store(false);
            return {true, "XSP stopped", {}};

        case atx::Operation::response:
        case atx::Operation::error:
            return {false, {}, {"invalid_direction", "Response protocol operations cannot be submitted as requests"}};
    }

    return {false, {}, {"unknown_operation", "ATX operation is not recognized"}};
}

bool Processor::is_initialized() const noexcept {
    return initialized_.load();
}

bool Processor::is_running() const noexcept {
    return running_.load();
}

} // namespace xenon::xsp
