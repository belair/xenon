#pragma once

#include "xenon/Atlanta/ATX/Protocol.hpp"

#include <mutex>

namespace xenon::atx_service {

class Service final {
public:
    Service(atx::Endpoint& cp, atx::Endpoint& hach);
    [[nodiscard]] atx::Response dispatch(const atx::Request& request);

private:
    atx::Endpoint& cp_;
    atx::Endpoint& hach_;
    // ATX is single-flight: only one request may be in progress at a time.
    std::mutex dispatch_mutex_;
};

} // namespace xenon::atx_service
