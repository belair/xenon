#include "xenon/Atlanta/Interface.hpp"

namespace xenon::atlanta {

Interface::Interface(atx_service::Service& service) noexcept : service_(service) {}

atx::Response Interface::submit(const atx::Request& request) {
    return service_.dispatch(request);
}

} // namespace xenon::atlanta
