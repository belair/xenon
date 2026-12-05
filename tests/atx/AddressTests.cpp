#include "support/Test.hpp"
#include "xenon/Atlanta/ATX/Address.hpp"
#include "xenon/Atlanta/ATX/Operation.hpp"
#include <cstdint>
void test_atx_addresses_and_operation_tokens(){
using namespace xenon::atx;
require(CP_ADDRESS==0b10110110,"CP binary address is fixed");
require(HACH_ADDRESS==0b10101011,"Hach binary address is fixed");
require(static_cast<std::uint8_t>(Operation::process)==0b00000010,"operation token is binary-defined");
require(is_known_destination(CP_ADDRESS)&&is_known_destination(HACH_ADDRESS),"both endpoint addresses are registered");
require(!is_known_destination(0),"unknown address is rejected");
}