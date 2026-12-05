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

bool Runtime::is_running() const noexcept {
    return processor_.is_running();
}

} // namespace xenon::hach
