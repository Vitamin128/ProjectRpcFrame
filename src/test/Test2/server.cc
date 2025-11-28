// #include"../../common/net.hpp"

#include"../../server/rpc_router.hpp"
#include"../../common/dispatcher.hpp"

void ConnectionBack(const gchrpc::BaseConnection::ptr &bp)
{
    std::cout<<"连接已建立11111111111111111"<<std::endl;
}
int main()
{
    auto server=gchrpc::Serverfactory::create(8080);
    server->setConnectionCallback(ConnectionBack);
    server->start();
}