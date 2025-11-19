#include"message.hpp"
#include<iostream>
using namespace gchrpc;
// int main()
// {
//     Json::Value v1;
//     v1["你的"]="?";
//     v1["我的"]=512;
//     v1["他的"]=812;
//     Json::StreamWriterBuilder build;

//     build["emitUTF8"]=true;

//     Json::StreamWriter* sw=build.newStreamWriter();

//     std::stringstream ss;

//     sw->write(v1,&ss);

//     std::string s1=ss.str();
//     std::cout<<ss.str()<<std::endl;
// }
gchrpc::RpcRequest::ptr cur=std::dynamic_pointer_cast<gchrpc::RpcRequest>
(gchrpc::MessageFactory::create(gchrpc::MType::REQ_RPC));

int main()
{
    Json::Value param;
    param["num1"]=11;
    param["num2"]=22;

}