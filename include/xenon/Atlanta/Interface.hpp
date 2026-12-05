#pragma once
#include "xenon/Atlanta/ATXService.hpp"
namespace xenon::atlanta {
class Interface final { public: explicit Interface(atx_service::Service&) noexcept; [[nodiscard]] atx::Response submit(const atx::Request&);
private: atx_service::Service& service_; };
}