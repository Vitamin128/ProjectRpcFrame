#include"../../net.hpp"
void messagecallback(const gchrpc::BaseConnection::ptr& CONN,gchrpc::BaseMessage::ptr& MSG)
{
    std::cout<<MSG->serialize()<<std::endl;
}
int main()
{
    gchrpc::BaseClient::ptr client=gchrpc::Clientfactory::create("127.0.0.1",8080);
    gchrpc::BaseMessage::ptr MSG=gchrpc::MessageFactory::create(gchrpc::MType::REQ_RPC);
    gchrpc::RpcRequest::ptr REQ=std::dynamic_pointer_cast<gchrpc::RpcRequest>(MSG);
    REQ->setMethod("艾尔登法环");
    Json::Value v1;
    v1["NUM1"]="褪色者";
    v1["NUM2"]=100;
    REQ->setParams(v1);
    client->setMessageCallback(messagecallback);
    client->connect();
    bool ret=client->send(REQ);
}
