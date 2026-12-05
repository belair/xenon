#include "support/Test.hpp"
#include "xenon/Atlanta/ATXService.hpp"
#include <atomic>
#include <chrono>
#include <thread>
#include <string>
namespace {
class CountingEndpoint final:public xenon::atx::Endpoint {
public:
    CountingEndpoint(std::uint8_t id,std::atomic<int>& active,std::atomic<int>& maximum)
        :id_(id),global_active_(active),global_maximum_(maximum){}
    std::uint8_t address()const noexcept override{return id_;}
    xenon::atx::Response handle(const xenon::atx::Request& r)override{
        const int current=++global_active_;
        int observed=global_maximum_.load();
        while(current>observed&&!global_maximum_.compare_exchange_weak(observed,current)){}
        std::this_thread::sleep_for(std::chrono::milliseconds(15));
        --global_active_;
        return {xenon::atx::PROTOCOL_VERSION,r.request_id,id_,xenon::atx::Operation::response,
            r.operation,xenon::atx::Status::success,"ok",std::nullopt};
    }
private:
    std::uint8_t id_;
    std::atomic<int>& global_active_;
    std::atomic<int>& global_maximum_;
};
}
void test_atx_allows_only_one_in_flight_request(){
    std::atomic<int> active{0},maximum{0};
    CountingEndpoint cp{xenon::atx::CP_ADDRESS,active,maximum};
    CountingEndpoint hach{xenon::atx::HACH_ADDRESS,active,maximum};
    xenon::atx_service::Service service(cp,hach);
    auto send=[&service](int id){
        xenon::atx::Request request;
        request.request_id=std::to_string(id);
        request.destination=id%2?xenon::atx::Destination::hach:xenon::atx::Destination::cp;
        (void)service.dispatch(request);
    };
    std::thread first(send,1),second(send,2),third(send,3);
    first.join();second.join();third.join();
    require(maximum.load()==1,"ATX permits only one request across both destinations at a time");
    require(active.load()==0,"all dispatched requests complete");
}