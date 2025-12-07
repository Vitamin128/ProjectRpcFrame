#include "../../client/rpc_client.hpp"
#include <ostream>

void Func(const std::string& S1,const std::string& S2)
{
    std::cout<<"client1:"<<S1<<":"<<S2<<std::endl;
}
int main()
{
    gchrpc::client::TopicClient client("127.0.0.1",9000);
    // client.Create("Add");
    // client.Subscribe("Add", Func);
    client.Publish("Add","Hello,World");
}