#pragma once

#include "xenon/Atlanta/ATX/Endpoint.hpp"
#include "xenon/XSP/Hach/Processor.hpp"

namespace xenon::hach {

class Runtime final : public atx::Endpoint {
public:
    [[nodiscard]] std::uint8_t address() const noexcept override;

    [[nodiscard]] atx::Response handle(
        const atx::Request& request
    ) override;

    [[nodiscard]] bool is_running() const;

private:
    Processor processor_;
};

}
