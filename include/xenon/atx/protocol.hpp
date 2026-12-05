#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace xenon::atx {

inline constexpr std::uint16_t protocol_version = 1;

// Operation IDs are permanent protocol allocations. Never renumber or reuse them.
inline constexpr std::uint16_t ATX_OP_INITIALIZE = 1;
inline constexpr std::uint16_t ATX_OP_PROCESS = 2;
inline constexpr std::uint16_t ATX_OP_RESPONSE = 3;
inline constexpr std::uint16_t ATX_OP_ERROR = 4;
inline constexpr std::uint16_t ATX_OP_HEALTH_CHECK = 5;
inline constexpr std::uint16_t ATX_OP_SHUTDOWN = 6;

enum class Operation : std::uint16_t {
    initialize = ATX_OP_INITIALIZE,
    process = ATX_OP_PROCESS,
    response = ATX_OP_RESPONSE,
    error = ATX_OP_ERROR,
    health_check = ATX_OP_HEALTH_CHECK,
    shutdown = ATX_OP_SHUTDOWN,
};

// Context IDs use a separate numeric range from operation IDs.
inline constexpr std::uint16_t ATX_CTX_WHAT = 101;
inline constexpr std::uint16_t ATX_CTX_WHO = 102;
inline constexpr std::uint16_t ATX_CTX_WHEN = 103;
inline constexpr std::uint16_t ATX_CTX_WHERE = 104;
inline constexpr std::uint16_t ATX_CTX_HOW = 105;
inline constexpr std::uint16_t ATX_CTX_WHY = 106;

enum class ContextField : std::uint16_t {
    what = ATX_CTX_WHAT,
    who = ATX_CTX_WHO,
    when = ATX_CTX_WHEN,
    where = ATX_CTX_WHERE,
    how = ATX_CTX_HOW,
    why = ATX_CTX_WHY,
};

// The raw numeric ID is retained in the envelope so unknown IDs can be rejected.
struct ContextValue {
    std::uint16_t field_id{};
    std::string value;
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
    std::vector<ContextValue> context;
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

[[nodiscard]] std::uint16_t context_field_code(ContextField field) noexcept;
[[nodiscard]] std::string_view context_field_name(ContextField field) noexcept;
[[nodiscard]] bool is_known_context_field(std::uint16_t field_id) noexcept;
[[nodiscard]] std::optional<std::string_view> context_value(
    const Request& request, ContextField field) noexcept;

} // namespace xenon::atx
