#include "../../server/rpc_server.hpp"

int main()
{
    gchrpc::server::TopicServer Server(9000);
    Server.Start();
}