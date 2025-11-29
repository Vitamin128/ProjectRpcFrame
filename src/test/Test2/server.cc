// #include"../../common/net.hpp"

#include"../../server/rpc_router.hpp"
#include"../../common/dispatcher.hpp"

void ConnectionBack(const gchrpc::BaseConnection::ptr &bp)
{
    // std::cout<<"连接已建立11111111111111111"<<std::endl;
    ILOG("外置测试connection函数:连接已经建立");
}

void MessageBack(const gchrpc::BaseConnection::ptr& conn, gchrpc::RpcRequest::ptr &msg)
{
    std::cout<<"消息发送到位"<<std::endl;
    // gchrpc::RpcRequest::ptr rpc=std::dynamic_pointer_cast<gchrpc::RpcRequest>(msg);
    std::cout<<msg->serialize()<<std::endl;
}

void func(const Json::Value& num1,Json::Value& num2)
{
    ELOG("开始执行");
    num2=num1["num1"].asInt()+num1["num2"].asInt();
}
int main()
{
    auto server=gchrpc::Serverfactory::create(8080);
    server->setConnectionCallback(ConnectionBack);
    // server->setMessageCallback(MessageBack);
    // gchrpc::server::RpcRouter rpcrouter;

    gchrpc::server::RpcRouter rpcrouter;
    gchrpc::server::ServiceDescribeFactory SDF;
    SDF.SetMethodName("add");
    SDF.SetParamsDesc("num1",gchrpc::server::VType::INTEGRAL);
    SDF.SetParamsDesc("num2",gchrpc::server::VType::INTEGRAL);
    SDF.SetReturnVtype(gchrpc::server::VType::INTEGRAL);
    SDF.SetServiceDescribe(func);
    gchrpc::server::ServiceDescribe::ptr SD=SDF.build();
    rpcrouter.registerMethod(SD);



    //success绑定router用于收取connection和message的函数
    auto it1=std::bind(&gchrpc::server::RpcRouter::onRpcRequest,&rpcrouter,std::placeholders::_1,std::placeholders::_2);
    // gchrpc::Dispatcher dispatcher;
    // gchrpc::CallbackT<gchrpc::RpcRequest> cb(it1);


    gchrpc::Dispatcher dispatcher;
    // auto it2=std::bind(&gchrpc::Callback::onMessage,&cb,std::placeholders::_1,std::placeholders::_2);
    dispatcher.registerHandler<gchrpc::RpcRequest>(gchrpc::MType::REQ_RPC,it1);


    auto it=std::bind(&gchrpc::Dispatcher::OnMessage,&dispatcher,std::placeholders::_1,std::placeholders::_2);
    server->setMessageCallback(it);
    server->start();
}