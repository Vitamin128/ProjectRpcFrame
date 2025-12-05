// #include"../../common/net.hpp"

#include"../../server/rpc_router.hpp"
#include"../../common/dispatcher.hpp"
#include"../../server/rpc_server.hpp"
void func(const Json::Value& params,Json::Value& result)
{
    result["result"]=params["num1"].asInt()+params["num2"].asInt();
}

int main()
{
    gchrpc::Address LocalAddress("0.0.0.0",8080);
    gchrpc::Address RegistryAddress("127.0.0.1",8090);
    gchrpc::server::RpcServer::ptr server=std::make_shared<gchrpc::server::RpcServer>(LocalAddress,true,RegistryAddress);
    gchrpc::server::ServiceDescribeFactory buildService;
    buildService.SetMethodName("Add");
    buildService.SetParamsDesc("num1",gchrpc::server::VType::INTEGRAL);
    buildService.SetParamsDesc("num2",gchrpc::server::VType::INTEGRAL);
    buildService.SetReturnVtype(gchrpc::server::VType::INTEGRAL);
    buildService.SetServiceDescribe(func);

    gchrpc::server::ServiceDescribe::ptr service=buildService.build();
    server->RegistryMethod(service);
    server->Start();

}