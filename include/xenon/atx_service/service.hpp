#pragma once

#include "xenon/atx/protocol.hpp"
#include "xenon/xsp/processor.hpp"

namespace xenon::atx_service {

class Service final {
public:
    explicit Service(xsp::Processor& processor) noexcept;
    [[nodiscard]] atx::Response dispatch(const atx::Request& request) const;

private:
    xsp::Processor& processor_;
};

} // namespace xenon::atx_service
