#pragma once
#include <cstdint>
namespace xenon::atx {
inline constexpr std::uint8_t CP_ADDRESS = 0b10110110;
inline constexpr std::uint8_t HACH_ADDRESS = 0b10101011;
enum class Destination : std::uint8_t { cp = CP_ADDRESS, hach = HACH_ADDRESS };
[[nodiscard]] constexpr std::uint8_t destination_address(Destination value) noexcept { return static_cast<std::uint8_t>(value); }
[[nodiscard]] constexpr bool is_known_destination(std::uint8_t value) noexcept { return value == CP_ADDRESS || value == HACH_ADDRESS; }
}