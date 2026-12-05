#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>

namespace xenon::atx {
inline constexpr std::size_t MAX_REQUEST_ID_SIZE = std::numeric_limits<std::uint16_t>::max();
inline constexpr std::size_t MAX_ERROR_CODE_SIZE = std::numeric_limits<std::uint16_t>::max();
inline constexpr std::size_t MAX_PAYLOAD_SIZE = 4U * 1024U * 1024U;
inline constexpr std::size_t MAX_RESULT_SIZE = 4U * 1024U * 1024U;
inline constexpr std::size_t MAX_ERROR_MESSAGE_SIZE = 4U * 1024U * 1024U;
}
