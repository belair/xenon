#pragma once
#include "xenon/Atlanta/ATX/Address.hpp"
#include "xenon/Atlanta/ATX/Operation.hpp"
#include <cstdint>
#include <string>
namespace xenon::atx {
inline constexpr std::uint8_t PROTOCOL_VERSION=0b00000001;
struct Request { std::uint8_t version{PROTOCOL_VERSION}; std::string request_id; Destination destination{Destination::hach}; Operation operation{Operation::process}; std::string payload; };
}