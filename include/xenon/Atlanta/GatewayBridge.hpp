#pragma once

#include "xenon/Atlanta/ATX/BinaryFrameAdapter.hpp"
#include "xenon/Atlanta/Transport.hpp"

#include <atomic>

namespace xenon::atlanta {
class GatewayBridge final {
public:
    GatewayBridge(Transport&, BinaryFrameAdapter&) noexcept;
    ~GatewayBridge();

    GatewayBridge(const GatewayBridge&) = delete;
    GatewayBridge& operator=(const GatewayBridge&) = delete;

    [[nodiscard]] bool start();
    void stop() noexcept;
    [[nodiscard]] bool is_running() const noexcept;

private:
    void receive(std::vector<std::uint8_t> frame);

    Transport& transport_;
    BinaryFrameAdapter& adapter_;
    std::atomic_bool running_{false};
};
}
