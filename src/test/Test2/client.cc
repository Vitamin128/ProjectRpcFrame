#include"../../server/rpc_router.hpp"
#include"../../common/dispatcher.hpp"
#include"../../client/requestor.hpp"
#include"../../client/rpc_caller.hpp"

void MessageBack(const gchrpc::BaseConnection::ptr& conn, gchrpc::BaseMessage::ptr &msg)
{
    std::cout<<"消息发送到位"<<std::endl;
    gchrpc::RpcResponse::ptr rpc=std::dynamic_pointer_cast<gchrpc::RpcResponse>(msg);
    std::cout<<rpc->serialize()<<std::endl;
}

int main()
{
    auto client=gchrpc::Clientfactory::create("127.0.0.1",8080);
    client->connect();


    // gchrpc::RpcRequest::ptr rpcq=gchrpc::MessageFactory::create<gchrpc::RpcRequest>();
    // rpcq->setId(gchrpc::UUID::uuid());
    // rpcq->setMethod("add");
    // // rpcq->setParams();
    // client->setMessageCallback(MessageBack);
    // Json::Value body;
    // body["num12"]=200;
    // body["num2"]=100;
    // rpcq->setParams(body);


    gchrpc::client::Requestor::ptr reqtor=std::make_shared<gchrpc::client::Requestor>();
    gchrpc::client::RpcCaller caller(reqtor);
    gchrpc::BaseConnection::ptr conn=client->connection();
    Json::Value params;
    params["num1"]=10;
    // client->setMessageCallback(MessageBack);
    params["num2"]=20;
    Json::Value result;

    auto it=bind(&gchrpc::client::Requestor::onResponse,reqtor,std::placeholders::_1,std::placeholders::_2);
    client->setMessageCallback(it);
    caller.call(conn,"add",params,result);
    std::string str;
    gchrpc::JSON::serialize(result,str);
    ILOG("%s",str.c_str());
    // client->send(rpcq);
    getchar(); 
}