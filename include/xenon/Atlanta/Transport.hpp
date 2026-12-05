#pragma once

#include <cstdint>
#include <functional>
#include <vector>

namespace xenon::atlanta {
class Transport {
public:
    using Receiver = std::function<void(std::vector<std::uint8_t>)>;

    virtual ~Transport() = default;
    [[nodiscard]] virtual bool start(Receiver receiver) = 0;
    [[nodiscard]] virtual bool send(const std::vector<std::uint8_t>& frame) = 0;
    virtual void stop() noexcept = 0;
};
}
