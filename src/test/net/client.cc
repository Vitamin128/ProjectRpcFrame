#include"../../dispatcher.hpp"
void messagecallback(const gchrpc::BaseConnection::ptr& CONN,gchrpc::BaseMessage::ptr& MSG)
{
    std::cout<<MSG->serialize()<<std::endl;
}
int main()
{
    gchrpc::BaseClient::ptr client=gchrpc::Clientfactory::create("127.0.0.1",8080);
    gchrpc::BaseMessage::ptr MSG1=gchrpc::MessageFactory::create(gchrpc::MType::REQ_RPC);
    gchrpc::BaseMessage::ptr MSG2=gchrpc::MessageFactory::create(gchrpc::MType::REQ_TOPIC);
    gchrpc::BaseMessage::ptr MSG3=gchrpc::MessageFactory::create(gchrpc::MType::REQ_SERVICE);
    gchrpc::BaseMessage::ptr MSG4=gchrpc::MessageFactory::create(gchrpc::MType::RSP_RPC);

    gchrpc::RpcRequest::ptr REQ1=std::dynamic_pointer_cast<gchrpc::RpcRequest>(MSG1);
    gchrpc::TopicRequest::ptr REQ2=std::dynamic_pointer_cast<gchrpc::TopicRequest>(MSG2);
    gchrpc::ServiceRequest::ptr REQ3=std::dynamic_pointer_cast<gchrpc::ServiceRequest>(MSG3);
    gchrpc::RpcResponse::ptr REQ4=std::dynamic_pointer_cast<gchrpc::RpcResponse>(MSG4);

    REQ1->setMethod("艾尔登法环");
    Json::Value v1;
    v1["NUM1"]="褪色者";
    v1["NUM2"]=100;
    REQ1->setParams(v1);
    // REQ1->setMType(gchrpc::MType::REQ_RPC);

    REQ2->setOptype(gchrpc::TopicOptype::TOPIC_PUBLISH);
    REQ2->setTopicKey("2");
    REQ2->setTopicMsg("漫天飞雨!!!!");
    // REQ2->setMType(gchrpc::MType::REQ_TOPIC);


    REQ3->setMethod("倒钩");
    REQ3->setHost(gchrpc::Address("127.0.0.1",8080));
    REQ3->setOptype(gchrpc::ServiceOptype::SERVICE_DISCOVERY);
    // REQ3->setMType(gchrpc::MType::REQ_SERVICE);

    REQ4->setResult("返回一个ResponseRpc");
    REQ4->setRCode(gchrpc::Rcode::RCODE_PARSE_FAILED);


    client->setMessageCallback(messagecallback);
    client->connect();
    bool ret1=client->send(REQ1);
    bool ret2=client->send(REQ2);
    bool ret3=client->send(REQ3);
    bool ret4=client->send(REQ4);
}
