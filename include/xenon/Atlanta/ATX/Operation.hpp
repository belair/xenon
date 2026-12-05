#pragma once
#include <cstdint>
#include <string_view>
namespace xenon::atx {
enum class Operation : std::uint8_t { initialize=0b00000001, process=0b00000010, response=0b00000011, error=0b00000100, health_check=0b00000101, shutdown=0b00000110 };
[[nodiscard]] constexpr bool is_request_operation(Operation v) noexcept { return v==Operation::initialize || v==Operation::process || v==Operation::health_check || v==Operation::shutdown; }
[[nodiscard]] std::string_view operation_name(Operation value) noexcept;
}