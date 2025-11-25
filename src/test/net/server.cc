#include"../../dispatcher.hpp"
void messagecallback1(const gchrpc::BaseConnection::ptr& CONN,gchrpc::RpcRequest::ptr& MSG)
{
    std::cout<<MSG->serialize()<<"RPC的请求"<<std::endl;
}
void messagecallback2(const gchrpc::BaseConnection::ptr& CONN,gchrpc::TopicRequest::ptr& MSG)
{
    std::cout<<MSG->serialize()<<"TOPIC的请求"<<std::endl;
}
void messagecallback3(const gchrpc::BaseConnection::ptr& CONN,gchrpc::ServiceRequest::ptr& MSG)
{
    std::cout<<MSG->serialize()<<"SERVICE的请求"<<std::endl;
}
int main()
{
    gchrpc::MuduoServer::ptr server=gchrpc::Serverfactory::create(8080);

    // gchrpc::Dispatcher dispatcher;
    std::shared_ptr<gchrpc::Dispatcher> dispatcher=std::make_shared<gchrpc::Dispatcher>();
    dispatcher->registerHandler<gchrpc::RpcRequest>(gchrpc::MType::REQ_RPC,messagecallback1);
    dispatcher->registerHandler<gchrpc::TopicRequest>(gchrpc::MType::REQ_TOPIC,messagecallback2);
    dispatcher->registerHandler<gchrpc::ServiceRequest>(gchrpc::MType::REQ_SERVICE,messagecallback3);

    // gchrpc::CallbackT<gchrpc::RpcRequest> RpcCall(messagecallback1);
    auto messagecallback0=std::bind(&gchrpc::Dispatcher::OnMessage,dispatcher.get(),std::placeholders::_1,std::placeholders::_2);
    server->setMessageCallback(messagecallback0);
    server->start();
}