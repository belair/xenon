#include "xenon/XSP/Application.hpp"
#include "xenon/Atlanta/ATX/Address.hpp"

namespace xenon::xsp {
Application::Application()
    : service_(cp_, hach_),
      atlanta_(service_),
      frame_adapter_(atlanta_) {}

atx::Response Application::initialize() {
    atx::Request request;
    request.request_id = "xenon-startup";
    request.destination = atx::Destination::hach;
    request.operation = atx::Operation::initialize;
    return atlanta_.submit(request);
}

atx::Response Application::submit(const atx::Request& request) {
    return atlanta_.submit(request);
}

atlanta::FrameResult Application::receive_frame(std::span<const std::uint8_t> frame) {
    return frame_adapter_.receive(frame);
}

bool Application::start_transport(atlanta::Transport& transport) {
    if (!is_running() || gateway_) return false;
    auto gateway = std::make_unique<atlanta::GatewayBridge>(transport, frame_adapter_);
    if (!gateway->start()) return false;
    gateway_ = std::move(gateway);
    return true;
}

void Application::stop_transport() noexcept {
    if (!gateway_) return;
    gateway_->stop();
    gateway_.reset();
}

atx::Response Application::shutdown() {
    stop_transport();
    atx::Request request;
    request.request_id = "xenon-shutdown";
    request.destination = atx::Destination::hach;
    request.operation = atx::Operation::shutdown;
    return atlanta_.submit(request);
}

bool Application::is_running() const {
    return hach_.is_running();
}
}
