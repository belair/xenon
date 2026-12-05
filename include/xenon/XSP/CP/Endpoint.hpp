#pragma once

#include "xenon/Atlanta/ATX/Protocol.hpp"

namespace xenon::cp {

class Endpoint final : public atx::Endpoint {
public:
    [[nodiscard]] std::uint8_t address() const noexcept override;
    [[nodiscard]] atx::Response handle(const atx::Request& request) override;
};

} // namespace xenon::cp
