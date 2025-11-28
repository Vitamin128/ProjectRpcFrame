#include"../../server/rpc_router.hpp"
#include"../../common/dispatcher.hpp"

int main()
{
    auto client=gchrpc::Clientfactory::create("127.0.0.1",8080);
    client->connect();
}