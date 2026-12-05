#pragma once

#include "xenon/Atlanta/ATXService.hpp"

namespace xenon::atlanta {

class Interface final {
public:
    explicit Interface(atx_service::Service& service) noexcept;
    [[nodiscard]] atx::Response submit(const atx::Request& request);

private:
    atx_service::Service& service_;
};

} // namespace xenon::atlanta
