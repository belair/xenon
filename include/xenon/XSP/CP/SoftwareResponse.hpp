#pragma once
#include "xenon/Atlanta/ATX/Request.hpp"
#include "xenon/Atlanta/ATX/Response.hpp"
#include <string>
namespace xenon::cp {
class SoftwareResponse final { public:
[[nodiscard]] static atx::Response success(const atx::Request&,std::string);
[[nodiscard]] static atx::Response failure(const atx::Request&,std::string,std::string);
};
}