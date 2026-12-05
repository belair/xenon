#include "support/Test.hpp"
#include "xenon/XSP/Application.hpp"
#include "xenon/Atlanta/ATX/BinaryCodec.hpp"

void test_application_lifecycle() {
    xenon::xsp::Application application;
    const auto started = application.initialize();
    require(started.status == xenon::atx::Status::success, "application should initialize Hach");
    require(application.is_running(), "application should report running after initialize");

    xenon::atx::Request request;
    request.request_id = "application-frame-01";
    request.destination = xenon::atx::Destination::cp;
    request.payload = "XSP frame path";
    const auto request_frame = xenon::atx::BinaryCodec::encode(request);
    const auto frame_result = application.receive_frame(request_frame);
    require(static_cast<bool>(frame_result), "application should accept binary ATX frames");
    const auto decoded_response = xenon::atx::BinaryCodec::decode_response(frame_result.frame);
    require(static_cast<bool>(decoded_response), "application should return a binary ATX response");
    require(decoded_response.response->result == request.payload, "binary response should contain CP result");
    const auto stopped = application.shutdown();
    require(stopped.status == xenon::atx::Status::success, "application should shut down Hach");
    require(!application.is_running(), "application should report stopped after shutdown");
}
