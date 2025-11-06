#include <muduo/net/TcpServer.h>
#include<muduo/net/EventLoop.h>
#include<muduo/net/TcpConnection.h>
#include<muduo/net/Buffer.h>
#include<iostream>
#include<string>
#include<unordered_map>

class DictServer
{
    public:
    DictServer(int port):_server(&_baseloop,
        muduo::net::InetAddress("0.0.0.0",port),
        "DictServer",
        muduo::net::TcpServer::kReusePort)
    {

    }
    private:
    muduo::net::EventLoop _baseloop;
    muduo::net::TcpServer _server;
};
