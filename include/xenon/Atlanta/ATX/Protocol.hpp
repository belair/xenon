#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace xenon::atx {

inline constexpr std::uint8_t PROTOCOL_VERSION = 0b00000001;

// ATX addresses are fixed 8-bit binary values.
inline constexpr std::uint8_t CP_ADDRESS = 0b10110110;
inline constexpr std::uint8_t HACH_ADDRESS = 0b10101011;

enum class Destination : std::uint8_t {
    cp = CP_ADDRESS,
    hach = HACH_ADDRESS,
};

// Operation tokens are also fixed 8-bit binary values.
enum class Operation : std::uint8_t {
    initialize = 0b00000001,
    process = 0b00000010,
    response = 0b00000011,
    error = 0b00000100,
    health_check = 0b00000101,
    shutdown = 0b00000110,
};

enum class Status : std::uint8_t {
    success = 0b00000001,
    failure = 0b00000010,
};

struct Error {
    std::string code;
    std::string message;
};

struct Request {
    std::uint8_t version{PROTOCOL_VERSION};
    std::string request_id;
    Destination destination{Destination::hach};
    Operation operation{Operation::process};
    std::string payload;
};

struct Response {
    std::uint8_t version{PROTOCOL_VERSION};
    std::string request_id;
    std::uint8_t responder{};
    Operation operation{Operation::response};
    Operation request_operation{Operation::process};
    Status status{Status::success};
    std::string result;
    std::optional<Error> error;
};

class Endpoint {
public:
    virtual ~Endpoint() = default;
    [[nodiscard]] virtual std::uint8_t address() const noexcept = 0;
    [[nodiscard]] virtual Response handle(const Request& request) = 0;
};

[[nodiscard]] constexpr std::uint8_t destination_address(Destination destination) noexcept {
    return static_cast<std::uint8_t>(destination);
}

[[nodiscard]] constexpr bool is_known_destination(std::uint8_t address) noexcept {
    return address == CP_ADDRESS || address == HACH_ADDRESS;
}

[[nodiscard]] constexpr bool is_request_operation(Operation operation) noexcept {
    return operation == Operation::initialize ||
           operation == Operation::process ||
           operation == Operation::health_check ||
           operation == Operation::shutdown;
}

[[nodiscard]] std::string_view operation_name(Operation operation) noexcept;

} // namespace xenon::atx
