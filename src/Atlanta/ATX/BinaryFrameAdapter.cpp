#include "xenon/Atlanta/ATX/BinaryFrameAdapter.hpp"
#include "xenon/Atlanta/ATX/BinaryCodec.hpp"

#include <utility>

namespace xenon::atlanta {
BinaryFrameAdapter::BinaryFrameAdapter(Interface& interface) noexcept
    : interface_(interface) {}

FrameResult BinaryFrameAdapter::receive(std::span<const std::uint8_t> frame) {
    const auto decoded = atx::BinaryCodec::decode(frame);
    if (!decoded) return {{}, decoded.error};

    const auto response = interface_.submit(*decoded.request);
    auto encoded = atx::BinaryCodec::encode(response);
    if (encoded.empty()) return {{}, "response_encoding_failed"};

    return {std::move(encoded), {}};
}
}
