#include<muduo/net/TcpServer.h>
#include<muduo/net/EventLoop.h>
#include<muduo/net/TcpConnection.h>
#include<muduo/net/Buffer.h>
#include<iostream>
#include<string>
#include<unordered_map>

using namespace muduo::net;

class DictServer{
    public:
    DictServer(int port):_server(_baseloop,
    InetAddress("0.0.0.0",port),"DictServer",TcpServer::kReusePort)
    {
        
    }
    private:
    EventLoop _baseloop;
    TcpServer _server;
};