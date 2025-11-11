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
    DictServer(int port):_server(&_baseloop,InetAddress("0.0.0.0",port),"DictServer",TcpServer::kReusePort)
    {
        _server.setConnectionCallback(std::bind(&DictServer::onConnection,this,std::placeholders::_1));
        _server.setMessageCallback(std::bind(&DictServer::onMessage,this,std::placeholders::_1
        ,std::placeholders::_2,std::placeholders::_3));
    }
    void start()
    {
        _server.start();
        _baseloop.loop();
    }
    private:
    void onConnection(const TcpConnectionPtr& conn)
    {
        if(conn->connected())
        {
            std::cout<<"CONNECTION IS SUCCESS";
        }
        else
        {
            std::cout<<"CONNECTION FAILURE";
        }
    }
    void onMessage(const TcpConnectionPtr& conn,Buffer* buf,muduo::Timestamp)
    {
        static std::unordered_map<std::string,std::string> dict_map={
            {"hello","你好"},
            {"world","世界"},
            {"gch","甘初豪"}
        };

        std::string msg=buf->retrieveAllAsString();
        std::string res;
        auto it=dict_map.find(msg);
        if(it!=dict_map.end())
        {
            res=it->second;
        }
        else
        {
            res="未知单词";
        }
        conn->send(res);

    }
    private:
    EventLoop _baseloop;
    TcpServer _server;
};

int main()
{
    DictServer dict(8080);
    dict.start();
}