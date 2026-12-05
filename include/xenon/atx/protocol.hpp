#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace xenon::atx {

inline constexpr std::uint16_t protocol_version = 1;

enum class Operation : std::uint16_t {
    initialize = 1,
    process = 2,
    response = 3,
    error = 4,
    health_check = 5,
    shutdown = 6,
};

enum class Status {
    success,
    failure,
};

struct Error {
    std::string code;
    std::string message;
};

struct Request {
    std::uint16_t version{protocol_version};
    std::string request_id;
    Operation operation{Operation::process};
    std::string payload;
};

struct Response {
    std::uint16_t version{protocol_version};
    std::string request_id;
    Operation operation{Operation::response};
    Operation request_operation{Operation::process};
    Status status{Status::success};
    std::string result;
    std::optional<Error> error;
};

[[nodiscard]] std::uint16_t operation_code(Operation operation) noexcept;
[[nodiscard]] std::string_view operation_name(Operation operation) noexcept;
[[nodiscard]] bool is_known_operation(std::uint16_t code) noexcept;
[[nodiscard]] bool is_request_operation(Operation operation) noexcept;

} // namespace xenon::atx
