#include "xenon/atlanta/interface.hpp"

#include "xenon/atx/protocol.hpp"

namespace xenon::atlanta {

Interface::Interface(atx_service::Service& service) noexcept : service_(service) {}

InterfaceResponse Interface::submit(const InterfaceRequest& request) const {
    const atx::Request atx_request{
        atx::protocol_version,
        request.request_id,
        atx::Operation::process,
        request.payload
    };
    const auto response = service_.dispatch(atx_request);

    if (response.status == atx::Status::success) {
        return {response.request_id, true, response.result};
    }
    const auto message = response.error.has_value()
        ? response.error->message
        : "Xenon returned an unspecified processing error";
    return {response.request_id, false, message};
}

} // namespace xenon::atlanta
