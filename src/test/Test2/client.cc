#include"../../server/rpc_router.hpp"
#include"../../common/dispatcher.hpp"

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
    gchrpc::RpcRequest::ptr rpcq=gchrpc::MessageFactory::create<gchrpc::RpcRequest>();
    rpcq->setId(gchrpc::UUID::uuid());
    rpcq->setMethod("add");
    // rpcq->setParams();
    client->setMessageCallback(MessageBack);
    Json::Value body;
    body["num1"]=200;
    body["num2"]=100;
    rpcq->setParams(body);
    client->send(rpcq);
    // client->setMessageCallback(MessageBack);
    getchar(); 
}