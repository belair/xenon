#include "support/Test.hpp"
#include "xenon/XSP/Application.hpp"

void test_application_lifecycle() {
    xenon::xsp::Application application;
    const auto started = application.initialize();
    require(started.status == xenon::atx::Status::success, "application should initialize Hach");
    require(application.is_running(), "application should report running after initialize");
    const auto stopped = application.shutdown();
    require(stopped.status == xenon::atx::Status::success, "application should shut down Hach");
    require(!application.is_running(), "application should report stopped after shutdown");
}
