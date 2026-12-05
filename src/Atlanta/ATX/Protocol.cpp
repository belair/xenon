#include "xenon/Atlanta/ATX/Protocol.hpp"

namespace xenon::atx {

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

} // namespace xenon::atx
