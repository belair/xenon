#include "support/Test.hpp"
#include "xenon/Atlanta/ATXService.hpp"
#include <atomic>
#include <chrono>
#include <thread>
#include <string>
namespace {
class CountingEndpoint final:public xenon::atx::Endpoint{
public: explicit CountingEndpoint(std::uint8_t id):id_(id){}
std::uint8_t address()const noexcept override{return id_;}
xenon::atx::Response handle(const xenon::atx::Request& r)override{
int n=++active;int old=maximum.load();while(n>old&&!maximum.compare_exchange_weak(old,n)){}
std::this_thread::sleep_for(std::chrono::milliseconds(15));--active;
return {xenon::atx::PROTOCOL_VERSION,r.request_id,id_,xenon::atx::Operation::response,r.operation,xenon::atx::Status::success,"ok",std::nullopt};
}
std::atomic<int> active{0},maximum{0};
private:std::uint8_t id_;
};}
void test_atx_allows_only_one_in_flight_request(){
CountingEndpoint cp{xenon::atx::CP_ADDRESS},hach{xenon::atx::HACH_ADDRESS};
xenon::atx_service::Service s(cp,hach);
auto send=[&s](int id){xenon::atx::Request r;r.request_id=std::to_string(id);r.destination=id%2?xenon::atx::Destination::hach:xenon::atx::Destination::cp;(void)s.dispatch(r);};
std::thread a(send,1),b(send,2),c(send,3);a.join();b.join();c.join();
require(cp.maximum==1&&hach.maximum==1,"router never overlaps endpoint execution");
require(cp.active==0&&hach.active==0,"all requests finish");
}