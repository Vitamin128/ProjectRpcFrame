#include"../../server/rpc_registry.hpp"
#include"../../server/rpc_server.hpp"
int main()
{
    // gchrpc::server::PDManager::ptr registry=std::make_shared<gchrpc::server::PDManager>();
    gchrpc::server::RegistryServer::ptr registry=std::make_shared<gchrpc::server::RegistryServer>(9090);
    registry->Start();
}