#include<muduo/net/TcpClient.h>
#include<muduo/net/EventLoop.h>
#include<muduo/net/EventLoopThread.h>
#include<muduo/net/TcpConnection.h>
#include<muduo/net/Buffer.h>
#include<muduo/base/CountDownLatch.h>
#include<iostream>
#include<string>

class DictClient{
    public:
    DictClient(const std::string& sip,int port):
    _baseloop(_loopthread.startLoop()),
    _downlatch(1),
    _client(_baseloop,muduo::net::InetAddress(sip,port),"DictClient")
    {
        _client.setConnectionCallback(std::bind(&DictClient::onConnection,this,std::placeholders::_1));
        _client.setMessageCallback(std::bind(&DictClient::onMessage,this
            ,std::placeholders::_1,std::placeholders::_2,std::placeholders::_3));
        _client.connect();
        _downlatch.wait();
    }
    bool Send(const std::string msg)
    {
        if(_conn->connected()==false)
        {
            std::cout<<"CONNECTION FAILURE";
            return false;
        }
        _conn->send(msg);
        return true;
    }
    private:
    void onConnection(const muduo::net::TcpConnectionPtr& conn)
    {
        if(conn->connected())
        {
            std::cout<<"CONNECTION SUCCESS"<<std::endl;
            _downlatch.countDown();
            _conn=conn;
        }
        else
        {
            std::cout<<"CONNECTION FAILURE"<<std::endl;
            _conn.reset();
        }
        
    }
    void onMessage(const muduo::net::TcpConnectionPtr& conn,muduo::net::Buffer* buffer,muduo::Timestamp)
    {
        std::string res=buffer->retrieveAllAsString();
        std::cout<<res<<std::endl;
    }
    private:
    muduo::net::TcpConnectionPtr _conn;
    muduo::CountDownLatch _downlatch;
    muduo::net::EventLoopThread _loopthread;
    muduo::net::EventLoop *_baseloop;
    muduo::net::TcpClient _client;
};

int main()
{
    DictClient dict("127.0.0.1",8080);
    while(1)
    {
        std::string msg;
        std::cin>>msg;
        dict.Send(msg);
    }
    return 0;
}