#include "xenon/XSP/Hach/Processor.hpp"
namespace xenon::hach {
ProcessorResult Processor::execute(const atx::Request& r){
const std::lock_guard lock{mutex_};
if(!running_)return {false,{},{"hach_stopped","Hach is shut down"}};
switch(r.operation){
case atx::Operation::initialize:initialized_=true;return {true,"Hach initialized",{}};
case atx::Operation::process:if(!initialized_)return {false,{},{"not_initialized","Hach must be initialized before processing"}};return {true,r.payload,{}};
case atx::Operation::health_check:return {true,initialized_?"ready":"not_initialized",{}};
case atx::Operation::shutdown:running_=false;return {true,"Hach stopped",{}};
case atx::Operation::response:case atx::Operation::error:return {false,{},{"invalid_direction","Response tokens are not request operations"}};
}
return {false,{},{"unknown_operation","ATX operation is not recognized"}};
}
bool Processor::is_running() const{const std::lock_guard lock{mutex_};return running_;}
}