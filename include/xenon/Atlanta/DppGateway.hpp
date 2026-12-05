#pragma once

#include "xenon/Atlanta/Transport.hpp"

#include <dpp/dpp.h>

#include <atomic>
#include <cstdint>
#include <mutex>
#include <string>
#include <thread>

namespace xenon::atlanta {

class DppGateway final : public Transport {
public:
    explicit DppGateway(std::string token);
    ~DppGateway() override;

    DppGateway(const DppGateway&) = delete;
    DppGateway& operator=(const DppGateway&) = delete;

    [[nodiscard]] bool start(Receiver receiver) override;
    [[nodiscard]] bool send(const std::vector<std::uint8_t>& frame) override;
    void stop() noexcept override;

private:
    void on_message(const dpp::message_create_t& event);

    std::string token_;
    dpp::cluster client_;
    Receiver receiver_;
    std::thread gateway_thread_;
    std::mutex mutex_;
    std::mutex event_mutex_;
    dpp::snowflake pending_channel_{0};
    std::string pending_request_id_;
    std::atomic_bool running_{false};
};

}
