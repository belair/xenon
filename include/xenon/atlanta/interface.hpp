#pragma once

#include "xenon/atx_service/service.hpp"

#include <string>

namespace xenon::atlanta {

// Platform-neutral request boundary. A future Discord adapter will translate
// gateway events into this type; Discord types do not enter the core.
struct InterfaceRequest {
    std::string request_id;
    std::string payload;
};

struct InterfaceResponse {
    std::string request_id;
    bool succeeded{false};
    std::string content;
};

class Interface final {
public:
    explicit Interface(atx_service::Service& service) noexcept;
    [[nodiscard]] InterfaceResponse submit(const InterfaceRequest& request) const;

private:
    atx_service::Service& service_;
};

} // namespace xenon::atlanta
