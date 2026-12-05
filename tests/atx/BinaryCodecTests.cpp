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
void test_binary_response_codec_round_trip() {
    xenon::atx::Response original;
    original.request_id = "resp-01";
    original.responder = xenon::atx::HACH_ADDRESS;
    original.operation = xenon::atx::Operation::response;
    original.request_operation = xenon::atx::Operation::process;
    original.status = xenon::atx::Status::success;
    original.result = "processed";
    const auto bytes = xenon::atx::BinaryCodec::encode(original);
    const auto decoded = xenon::atx::BinaryCodec::decode_response(bytes);
    require(static_cast<bool>(decoded), "binary response should decode");
    require(decoded.response->request_id == original.request_id, "response ID should round trip");
    require(decoded.response->responder == original.responder, "responder should round trip");
    require(decoded.response->result == original.result, "response result should round trip");
    require(decoded.response->request_operation == original.request_operation, "original operation should round trip");
}
void test_binary_response_codec_round_trip_error() {
    xenon::atx::Response original;
    original.request_id = "resp-err";
    original.responder = xenon::atx::CP_ADDRESS;
    original.operation = xenon::atx::Operation::error;
    original.request_operation = xenon::atx::Operation::process;
    original.status = xenon::atx::Status::failure;
    original.error = xenon::atx::Error{"bad_request", "Request rejected"};
    const auto bytes = xenon::atx::BinaryCodec::encode(original);
    const auto decoded = xenon::atx::BinaryCodec::decode_response(bytes);
    require(static_cast<bool>(decoded), "binary error response should decode");
    require(decoded.response->error.has_value(), "error details should be present");
    require(decoded.response->error->code == "bad_request", "error code should round trip");
    require(decoded.response->error->message == "Request rejected", "error message should round trip");
}

void test_binary_codec_rejects_invalid_request_operation_on_encode() {
    xenon::atx::Request request;
    request.request_id = "invalid-op";
    request.operation = xenon::atx::Operation::response;
    require(xenon::atx::BinaryCodec::encode(request).empty(),
            "request encoder must reject response-only operations");
}

void test_binary_codec_rejects_response_status_operation_mismatch() {
    xenon::atx::Response response;
    response.request_id = "mismatch";
    response.responder = xenon::atx::CP_ADDRESS;
    response.operation = xenon::atx::Operation::error;
    response.request_operation = xenon::atx::Operation::process;
    response.status = xenon::atx::Status::success;
    require(xenon::atx::BinaryCodec::encode(response).empty(),
            "response encoder must reject mismatched status and operation");
}
