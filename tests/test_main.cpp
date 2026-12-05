#include <iostream>
void test_binary_codec_round_trip();
void test_gateway_bridge_transports_binary_request_and_response();
void test_gateway_bridge_rejects_duplicate_start();
void test_atlanta_binary_frame_adapter_round_trip();
void test_atlanta_binary_frame_adapter_rejects_invalid_frame();
void test_binary_codec_rejects_invalid_destination();
void test_binary_response_codec_round_trip();
void test_binary_response_codec_round_trip_error();
void test_atx_addresses_and_operation_tokens();
void test_atx_request_validation();
void test_atx_routes_to_selected_endpoint();
void test_atx_allows_only_one_in_flight_request();
void test_cp_processes_its_own_requests();
void test_hach_lifecycle_and_software_response();
void test_application_lifecycle();
int main() {
    test_binary_codec_round_trip();
    test_gateway_bridge_transports_binary_request_and_response();
    test_gateway_bridge_rejects_duplicate_start();
    test_atlanta_binary_frame_adapter_round_trip();
    test_atlanta_binary_frame_adapter_rejects_invalid_frame();
    test_binary_codec_rejects_invalid_destination();
    test_binary_response_codec_round_trip();
    test_binary_response_codec_round_trip_error();
    test_atx_addresses_and_operation_tokens();
    test_atx_request_validation();
    test_atx_routes_to_selected_endpoint();
    test_atx_allows_only_one_in_flight_request();
    test_cp_processes_its_own_requests();
    test_hach_lifecycle_and_software_response();
    test_application_lifecycle();
    std::cout << "All Xenon tests passed\\n";
}
