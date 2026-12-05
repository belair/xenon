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
    switch (code) {
        case ATX_OP_INITIALIZE:
        case ATX_OP_PROCESS:
        case ATX_OP_RESPONSE:
        case ATX_OP_ERROR:
        case ATX_OP_HEALTH_CHECK:
        case ATX_OP_SHUTDOWN:
            return true;
        default:
            return false;
    }
}

bool is_request_operation(Operation operation) noexcept {
    return operation == Operation::initialize ||
           operation == Operation::process ||
           operation == Operation::health_check ||
           operation == Operation::shutdown;
}

std::uint16_t context_field_code(ContextField field) noexcept {
    return static_cast<std::uint16_t>(field);
}

std::string_view context_field_name(ContextField field) noexcept {
    switch (field) {
        case ContextField::what: return "what";
        case ContextField::who: return "who";
        case ContextField::when: return "when";
        case ContextField::where: return "where";
        case ContextField::how: return "how";
        case ContextField::why: return "why";
    }
    return "unknown";
}

bool is_known_context_field(std::uint16_t field_id) noexcept {
    switch (field_id) {
        case ATX_CTX_WHAT:
        case ATX_CTX_WHO:
        case ATX_CTX_WHEN:
        case ATX_CTX_WHERE:
        case ATX_CTX_HOW:
        case ATX_CTX_WHY:
            return true;
        default:
            return false;
    }
}

std::optional<std::string_view> context_value(
    const Request& request, ContextField field) noexcept {
    const auto id = context_field_code(field);
    for (const auto& entry : request.context) {
        if (entry.field_id == id) {
            return entry.value;
        }
    }
    return std::nullopt;
}

} // namespace xenon::atx
