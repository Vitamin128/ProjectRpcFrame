#include"../../server/rpc_server.hpp"

int main()
{
    gchrpc::server::RegistryServer registry(8080);
    registry.Start();
}