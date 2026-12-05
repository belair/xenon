#include "xenon/Atlanta/GatewayBridge.hpp"

#include <utility>

namespace xenon::atlanta {
GatewayBridge::GatewayBridge(Transport& transport, BinaryFrameAdapter& adapter) noexcept
    : transport_(transport), adapter_(adapter) {}

GatewayBridge::~GatewayBridge() {
    stop();
}

bool GatewayBridge::start() {
    bool expected = false;
    if (!running_.compare_exchange_strong(expected, true)) return false;

    if (!transport_.start([this](std::vector<std::uint8_t> frame) {
            receive(std::move(frame));
        })) {
        running_.store(false);
        return false;
    }
    return true;
}

void GatewayBridge::stop() noexcept {
    if (!running_.exchange(false)) return;
    transport_.stop();
}

bool GatewayBridge::is_running() const noexcept {
    return running_.load();
}

void GatewayBridge::receive(std::vector<std::uint8_t> frame) {
    if (!running_.load()) return;
    const auto response = adapter_.receive(frame);
    if (response) static_cast<void>(transport_.send(response.frame));
}
}
