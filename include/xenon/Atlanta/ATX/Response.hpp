#pragma once
#include "xenon/Atlanta/ATX/Operation.hpp"
#include <cstdint>
#include <optional>
#include <string>
namespace xenon::atx {
enum class Status : std::uint8_t { success=0b00000001, failure=0b00000010 };
struct Error { std::string code; std::string message; };
struct Response { std::uint8_t version{1}; std::string request_id; std::uint8_t responder{}; Operation operation{Operation::response}; Operation request_operation{Operation::process}; Status status{Status::success}; std::string result; std::optional<Error> error; };
[[nodiscard]] Response make_error_response(const std::string&, Operation, std::uint8_t, std::string, std::string);
}