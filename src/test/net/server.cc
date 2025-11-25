#include"../../dispatcher.hpp"
void RPCOnMessageCallBack1(const gchrpc::BaseConnection::ptr&conn,gchrpc::RpcRequest::ptr& msg)
{
    std::cout<<msg->serialize()<<"RPC"<<std::endl;
}
void RPCOnMessageCallBack2(const gchrpc::BaseConnection::ptr&conn,gchrpc::TopicRequest::ptr& msg)
{
    std::cout<<msg->serialize()<<"TOPIC"<<std::endl;
}
void RPCOnMessageCallBack3(const gchrpc::BaseConnection::ptr&conn,gchrpc::ServiceRequest::ptr& msg)
{
    std::cout<<msg->serialize()<<"SERVICE"<<std::endl;
}
int main()
{
    gchrpc::MuduoServer::ptr server=gchrpc::Serverfactory::create(8080);

    std::shared_ptr<gchrpc::Dispatcher>dispatcher=std::make_shared<gchrpc::Dispatcher>();
    dispatcher->registerHandler<gchrpc::RpcRequest>(gchrpc::MType::REQ_RPC,RPCOnMessageCallBack1);
    dispatcher->registerHandler<gchrpc::TopicRequest>(gchrpc::MType::REQ_TOPIC,RPCOnMessageCallBack2);
    dispatcher->registerHandler<gchrpc::ServiceRequest>(gchrpc::MType::REQ_SERVICE,RPCOnMessageCallBack3);

    auto item=std::bind(&gchrpc::Dispatcher::OnMessage,dispatcher,std::placeholders::_1,std::placeholders::_2);
    server->setMessageCallback(item);

    server->start();
}