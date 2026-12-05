#pragma once
#include "xenon/Atlanta/ATX/Request.hpp"
#include "xenon/Atlanta/ATX/Response.hpp"
namespace xenon::atx {
class Endpoint { public: virtual ~Endpoint()=default; [[nodiscard]] virtual std::uint8_t address() const noexcept=0; [[nodiscard]] virtual Response handle(const Request&)=0; };
}