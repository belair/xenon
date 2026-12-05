#include "support/Test.hpp"
#include "xenon/Atlanta/GatewayBridge.hpp"
#include "xenon/Atlanta/ATX/BinaryCodec.hpp"
#include "xenon/Atlanta/ATXService.hpp"
#include "xenon/Atlanta/Interface.hpp"
#include "xenon/XSP/CP/Endpoint.hpp"
#include "xenon/XSP/Hach/Runtime.hpp"

#include <functional>
#include <utility>
#include <vector>

namespace {
class FakeTransport final : public xenon::atlanta::Transport {
public:
    bool start(Receiver receiver) override {
        if (started) return false;
        receiver_ = std::move(receiver);
        started = true;
        return true;
    }

    bool send(const std::vector<std::uint8_t>& frame) override {
        if (!started) return false;
        sent.push_back(frame);
        return true;
    }

    void stop() noexcept override {
        started = false;
        receiver_ = {};
    }

    void deliver(std::vector<std::uint8_t> frame) {
        if (receiver_) receiver_(std::move(frame));
    }

    bool started{false};
    std::vector<std::vector<std::uint8_t>> sent;

private:
    Receiver receiver_;
};
}

void test_gateway_bridge_transports_binary_request_and_response() {
    xenon::cp::Endpoint cp;
    xenon::hach::Runtime hach;
    xenon::atx_service::Service service(cp, hach);
    xenon::atlanta::Interface interface(service);
    xenon::atlanta::BinaryFrameAdapter adapter(interface);
    FakeTransport transport;
    xenon::atlanta::GatewayBridge bridge(transport, adapter);

    require(bridge.start(), "gateway bridge should start");
    require(bridge.is_running() && transport.started, "transport should be active");

    xenon::atx::Request request;
    request.request_id = "gateway-01";
    request.destination = xenon::atx::Destination::cp;
    request.payload = "transport payload";
    transport.deliver(xenon::atx::BinaryCodec::encode(request));

    require(transport.sent.size() == 1, "bridge should send one binary response");
    const auto decoded = xenon::atx::BinaryCodec::decode_response(transport.sent.front());
    require(static_cast<bool>(decoded), "transport output should decode as an ATX response");
    require(decoded.response->result == request.payload, "transport response should contain CP result");

    bridge.stop();
    require(!bridge.is_running() && !transport.started, "bridge should stop transport");
}

void test_gateway_bridge_rejects_duplicate_start() {
    xenon::cp::Endpoint cp;
    xenon::hach::Runtime hach;
    xenon::atx_service::Service service(cp, hach);
    xenon::atlanta::Interface interface(service);
    xenon::atlanta::BinaryFrameAdapter adapter(interface);
    FakeTransport transport;
    xenon::atlanta::GatewayBridge bridge(transport, adapter);

    require(bridge.start(), "first bridge start should succeed");
    require(!bridge.start(), "duplicate bridge start should be rejected");
    bridge.stop();
}
