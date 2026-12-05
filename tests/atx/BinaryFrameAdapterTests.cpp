#include "support/Test.hpp"
#include "xenon/Atlanta/ATX/BinaryFrameAdapter.hpp"
#include "xenon/Atlanta/ATX/BinaryCodec.hpp"
#include "xenon/Atlanta/ATXService.hpp"
#include "xenon/XSP/CP/Endpoint.hpp"
#include "xenon/XSP/Hach/Runtime.hpp"

void test_atlanta_binary_frame_adapter_round_trip() {
    xenon::cp::Endpoint cp;
    xenon::hach::Runtime hach;
    xenon::atx_service::Service service(cp, hach);
    xenon::atlanta::Interface interface(service);
    xenon::atlanta::BinaryFrameAdapter adapter(interface);

    xenon::atx::Request request;
    request.request_id = "frame-cp-01";
    request.destination = xenon::atx::Destination::cp;
    request.operation = xenon::atx::Operation::process;
    request.payload = "Atlanta to CP";

    const auto request_frame = xenon::atx::BinaryCodec::encode(request);
    const auto result = adapter.receive(request_frame);
    require(static_cast<bool>(result), "adapter should return a response frame");

    const auto response = xenon::atx::BinaryCodec::decode_response(result.frame);
    require(static_cast<bool>(response), "adapter response should be valid binary");
    require(response.response->request_id == request.request_id, "adapter should preserve request ID");
    require(response.response->responder == xenon::atx::CP_ADDRESS, "CP should construct the response");
    require(response.response->result == request.payload, "CP result should reach Atlanta");
}

void test_atlanta_binary_frame_adapter_rejects_invalid_frame() {
    xenon::cp::Endpoint cp;
    xenon::hach::Runtime hach;
    xenon::atx_service::Service service(cp, hach);
    xenon::atlanta::Interface interface(service);
    xenon::atlanta::BinaryFrameAdapter adapter(interface);

    const std::vector<std::uint8_t> invalid{0x00, 0x01};
    const auto result = adapter.receive(invalid);
    require(!static_cast<bool>(result), "invalid frame should not produce a response");
    require(result.error == "frame_too_short", "adapter should expose the codec error");
}
