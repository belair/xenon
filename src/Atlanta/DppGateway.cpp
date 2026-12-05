#include "xenon/Atlanta/DppGateway.hpp"

#include "xenon/Atlanta/ATX/Address.hpp"
#include "xenon/Atlanta/ATX/BinaryCodec.hpp"

#include <iostream>
#include <utility>

namespace xenon::atlanta {

DppGateway::DppGateway(std::string token)
    : token_(std::move(token)),
      client_(token_, dpp::i_default_intents | dpp::i_message_content) {
    client_.on_ready([this](const dpp::ready_t&) {
        std::cout << "Connected to Discord as " << client_.me.username << '\n';
    });
    client_.on_message_create([this](const dpp::message_create_t& event) {
        on_message(event);
    });
    client_.on_log([](const dpp::log_t& event) {
        if (event.severity >= dpp::ll_warning) {
            std::cerr << "[Discord] " << event.message << '\n';
        }
    });
}

DppGateway::~DppGateway() {
    stop();
}

bool DppGateway::start(Receiver receiver) {
    if (token_.empty() || !receiver) return false;
    bool expected = false;
    if (!running_.compare_exchange_strong(expected, true)) return false;

    receiver_ = std::move(receiver);
    try {
        gateway_thread_ = std::thread([this] {
            try {
                client_.start(dpp::st_return);
            } catch (const std::exception& error) {
                std::cerr << "Discord gateway stopped: " << error.what() << '\n';
                running_.store(false);
            }
        });
    } catch (...) {
        running_.store(false);
        receiver_ = {};
        return false;
    }
    return true;
}

bool DppGateway::send(const std::vector<std::uint8_t>& frame) {
    const auto decoded = atx::BinaryCodec::decode_response(frame);
    if (!decoded || !decoded.response) return false;

    const auto& response = *decoded.response;
    dpp::snowflake channel{0};
    {
        const std::lock_guard lock{mutex_};
        if (pending_channel_ == 0 || response.request_id != pending_request_id_) {
            return false;
        }
        channel = pending_channel_;
        pending_channel_ = 0;
        pending_request_id_.clear();
    }

    std::string content;
    if (response.status == atx::Status::success) {
        content = response.result;
    } else if (response.error) {
        content = "Xenon error [" + response.error->code + "]: " + response.error->message;
    } else {
        content = "Xenon could not process that request.";
    }

    if (content.empty()) content = "Xenon completed the request without a text response.";
    constexpr std::size_t discord_message_limit = 2000;
    if (content.size() > discord_message_limit) {
        content.resize(discord_message_limit - 3);
        content += "...";
    }

    client_.message_create(dpp::message(channel, content));
    return true;
}

void DppGateway::stop() noexcept {
    if (!running_.exchange(false) && !gateway_thread_.joinable()) return;
    client_.shutdown();
    if (gateway_thread_.joinable()) gateway_thread_.join();
    {
        const std::lock_guard lock{mutex_};
        pending_channel_ = 0;
        pending_request_id_.clear();
    }
    receiver_ = {};
}

void DppGateway::on_message(const dpp::message_create_t& event) {
    const std::lock_guard event_lock{event_mutex_};
    if (!running_.load() || event.msg.author.is_bot() ||
        event.msg.content.empty() || !receiver_) {
        return;
    }

    std::string payload = event.msg.content;
    const std::string mention = client_.me.get_mention();
    const auto mention_position = payload.find(mention);
    if (mention_position == std::string::npos) return;
    payload.erase(mention_position, mention.size());
    const auto first = payload.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return;
    payload.erase(0, first);
    const auto last = payload.find_last_not_of(" \t\r\n");
    payload.erase(last + 1);

    atx::Request request;
    request.request_id = std::to_string(event.msg.id);
    request.destination = atx::Destination::hach;
    request.operation = atx::Operation::process;
    request.payload = std::move(payload);

    auto frame = atx::BinaryCodec::encode(request);
    if (frame.empty()) return;

    {
        const std::lock_guard lock{mutex_};
        pending_channel_ = event.msg.channel_id;
        pending_request_id_ = request.request_id;
    }

    receiver_(std::move(frame));
}

}
