#include "support/Test.hpp"
#include "xenon/Atlanta/ATX/BinaryCodec.hpp"

void test_binary_codec_round_trip() {
    xenon::atx::Request original;
    original.request_id = "req-01";
    original.destination = xenon::atx::Destination::hach;
    original.operation = xenon::atx::Operation::process;
    original.payload = "hello";
    const auto bytes = xenon::atx::BinaryCodec::encode(original);
    const auto decoded = xenon::atx::BinaryCodec::decode(bytes);
    require(static_cast<bool>(decoded), "binary request should decode");
    require(decoded.request->request_id == original.request_id, "request ID should round trip");
    require(decoded.request->destination == original.destination, "destination should round trip");
    require(decoded.request->operation == original.operation, "operation should round trip");
    require(decoded.request->payload == original.payload, "payload should round trip");
}
void test_binary_codec_rejects_invalid_destination() {
    xenon::atx::Request request;
    request.request_id = "req-02";
    auto bytes = xenon::atx::BinaryCodec::encode(request);
    bytes[1] = 0xff;
    const auto decoded = xenon::atx::BinaryCodec::decode(bytes);
    require(!static_cast<bool>(decoded), "invalid destination must be rejected");
    require(decoded.error == "unknown_destination", "invalid destination error should be clear");
}
