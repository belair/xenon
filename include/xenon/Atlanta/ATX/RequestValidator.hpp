#pragma once
#include "xenon/Atlanta/ATX/Request.hpp"
#include <optional>
namespace xenon::atx {
struct ValidationError { const char* code; const char* message; };
class RequestValidator final { public: [[nodiscard]] static std::optional<ValidationError> validate(const Request&) noexcept; };
}