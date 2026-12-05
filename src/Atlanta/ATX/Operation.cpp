#include "xenon/Atlanta/ATX/Operation.hpp"
namespace xenon::atx {
std::string_view operation_name(Operation v) noexcept {
switch(v){case Operation::initialize:return "initialize";case Operation::process:return "process";case Operation::response:return "response";case Operation::error:return "error";case Operation::health_check:return "health_check";case Operation::shutdown:return "shutdown";} return "unknown";
}
}