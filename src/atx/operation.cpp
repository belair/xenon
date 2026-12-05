#include "xenon/atx/protocol.hpp"

namespace xenon::atx {

std::uint16_t operation_code(Operation operation) noexcept {
    return static_cast<std::uint16_t>(operation);
}

std::string_view operation_name(Operation operation) noexcept {
    switch (operation) {
        case Operation::initialize: return "initialize";
        case Operation::process: return "process";
        case Operation::response: return "response";
        case Operation::error: return "error";
        case Operation::health_check: return "health_check";
        case Operation::shutdown: return "shutdown";
    }
    return "unknown";
}

bool is_known_operation(std::uint16_t code) noexcept {
    return code >= operation_code(Operation::initialize) &&
           code <= operation_code(Operation::shutdown);
}

bool is_request_operation(Operation operation) noexcept {
    return operation == Operation::initialize ||
           operation == Operation::process ||
           operation == Operation::health_check ||
           operation == Operation::shutdown;
}

} // namespace xenon::atx
