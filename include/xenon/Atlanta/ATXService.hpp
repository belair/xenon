#pragma once
#include "xenon/Atlanta/ATX/Endpoint.hpp"
#include <mutex>
namespace xenon::atx_service {
class Service final { public: Service(atx::Endpoint&,atx::Endpoint&); [[nodiscard]] atx::Response dispatch(const atx::Request&);
private: atx::Endpoint& cp_; atx::Endpoint& hach_; std::mutex dispatch_mutex_; };
}