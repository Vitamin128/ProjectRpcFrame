#include"../../server/rpc_router.hpp"
#include"../../common/dispatcher.hpp"
#include"../../client/requestor.hpp"
#include"../../client/rpc_caller.hpp"
#include"../../client/rpc_client.hpp"

int main()
{
    gchrpc::client::RpcClient::ptr client=std::make_shared<gchrpc::client::RpcClient>(true,"127.0.0.1",8080);
    Json::Value params;
    params["num1"]=100;
    params["num2"]=100;
    Json::Value result;
    client->call("Add",params,result);
    std::cout<<result["result"].asInt()<<std::endl;
    while(1)
    {
        sleep(1);
    }
}