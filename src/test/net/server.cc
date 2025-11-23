#include"../../net.hpp"
void messagecallback(const gchrpc::BaseConnection::ptr& CONN,gchrpc::BaseMessage::ptr& MSG)
{
    std::cout<<MSG->serialize()<<std::endl;
}
int main()
{
    gchrpc::MuduoServer::ptr server=gchrpc::Serverfactory::create(8080);
    server->setMessageCallback(messagecallback);
    server->start();
}