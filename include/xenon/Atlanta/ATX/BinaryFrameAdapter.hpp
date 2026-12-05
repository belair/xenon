#pragma once

#include "xenon/Atlanta/Interface.hpp"

#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace xenon::atlanta {
struct FrameResult final {
    std::vector<std::uint8_t> frame;
    std::string error;

    [[nodiscard]] explicit operator bool() const noexcept {
        return !frame.empty();
    }
};

class BinaryFrameAdapter final {
public:
    explicit BinaryFrameAdapter(Interface&) noexcept;
    [[nodiscard]] FrameResult receive(std::span<const std::uint8_t>);

private:
    Interface& interface_;
};
}
