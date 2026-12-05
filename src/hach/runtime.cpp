#include "xenon/hach/runtime.hpp"

namespace xenon::hach {

Runtime::Runtime() noexcept
    : processor_{}, atx_service_{processor_}, atlanta_{atx_service_} {}

bool Runtime::initialize() {
    const atx::Request request{
        atx::protocol_version, "hach.initialize",
        atx::Operation::initialize, {}
    };
    return atx_service_.dispatch(request).status == atx::Status::success;
}

atlanta::InterfaceResponse Runtime::process(
    const atlanta::InterfaceRequest& request) {
    return atlanta_.submit(request);
}

bool Runtime::health_check() {
    const atx::Request request{
        atx::protocol_version, "hach.health",
        atx::Operation::health_check, {}
    };
    const auto response = atx_service_.dispatch(request);
    return response.status == atx::Status::success && response.result == "ready";
}

bool Runtime::shutdown() {
    const atx::Request request{
        atx::protocol_version, "hach.shutdown",
        atx::Operation::shutdown, {}
    };
    return atx_service_.dispatch(request).status == atx::Status::success;
}

bool Runtime::is_running() const noexcept {
    return processor_.is_running();
}

} // namespace xenon::hach
