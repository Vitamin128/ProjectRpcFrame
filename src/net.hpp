// #include<muduo/base/Logging.h>
#include<muduo/net/EventLoop.h>
#include<muduo/net/InetAddress.h>
#include<muduo/net/TcpServer.h>
#include<muduo/net/TcpConnection.h>
#include<muduo/net/Buffer.h>
#include<muduo/net/TcpClient.h>
#include<muduo/net/EventLoopThread.h>
#include"fields.hpp"
#include"message.hpp"
#include"abstract.hpp"
#include"abstract.hpp"
#include<unordered_map>
#include<mutex>

namespace gchrpc
{
    class MuduoBuffer:public BaseBuffer
    {
        public:
        using ptr=std::shared_ptr<MuduoBuffer>;

        //查看缓冲区中还有多少字节可读
        virtual size_t readableSize()override{
            return _buf->readableBytes();
        }

        //返回前4个字节的整型值但不读取
        virtual int32_t peekInt32() override{
            return _buf->peekInt32();
        }

        //丢弃前面四个字节的数据,配合peekInt32使用读取
        virtual void retrieveInt32()override{
            return _buf->retrieveInt32();
        }

        //读取前面4个字节的数据并移动读取指针
        virtual int32_t readInt32()override{
            return _buf->readInt32();
        }

        //读取前len个字节的数据,并移动指针,以string的形式返回
        virtual std::string retrieveAsString(size_t len)override{
            return _buf->retrieveAsString(len);
        }
        private:
        muduo::net::Buffer *_buf;
    };

    class BufferFactory{

        //Args模板用于打包参数
        template<typename ...Args>
        static MuduoBuffer::ptr create(Args&& ...args)
        {
            //forward<Args>,其中Args用于args的左值右值转化的参照...用于拆解args和Args
            return std::make_shared<MuduoBuffer>(std::forward<Args>(args)...);
        }
    };

    class LVProtocol:public BaseProtocol
    {
        public:
        using ptr=std::shared_ptr<LVProtocol>;
        virtual bool canProcessed(const BaseBuffer::ptr &buf)override
        {
            //检查缓冲区中是否有4个字节,如果4个字节都没有那连报文都不知道多长
            if(buf->readableSize()<lenFieldsLength)
            {
                return false;
            }
            //将前4个字节表示的报文长度返回给total_len,表示这个报文主体的大小
            int32_t total_len=buf->peekInt32();

            //不仅报文的主体,还需要前面表示大小的前4个字节
            if(buf->readableSize()<(total_len+lenFieldsLength))
            {
                return false;
            }
            return true;
        }
        virtual bool onMessage(const BaseBuffer::ptr& buf,BaseMessage::ptr& msg)override
        {
            int total_len=buf->readInt32();//获取报文总长度
            MType mtype=(MType)buf->readInt32();//获取消息类型
            int32_t idlen=buf->readInt32();//获取消息id的长度
            int32_t body_len=total_len-idlen-idlenFieldsLength-mtypeFieldsLength;//获取消息主体的长度
            std::string id=buf->retrieveAsString(idlen);//获取消息id
            std::string body=buf->retrieveAsString(body_len);//获取消息主体
            msg=MessageFactory::create(mtype);//创建一个消息对象
            if(!msg)
            {
                ELOG("消息类型错误,构造消息对象失败!");
                return false;
            }
            bool ret=msg->unserialize(body);//将body用于构建消息对象
            if(ret)
            {
                ELOG("消息正文反序列化失败!");
                return false;
            }
            msg->setId(id);//设置消息id
            msg->setMType(mtype);//设置消息类型,虽然这个类已经是消息类型,但还是要明确一下的
            return true;
        }

        virtual std::string serialize(const BaseMessage::ptr& msg)override{
            std::string body=msg->serialize();//主体消息的大小
            std::string id=msg->rid();//取出id
            int32_t mtype=htonl((int32_t)msg->mtype());//将mtype转化为网络字节序
            int32_t alllen=idlenFieldsLength+mtypeFieldsLength+id.size()+body.size();//计算全部的大小
            int32_t nall=htonl(alllen);//将全部的大小转化为网络字节序

            int32_t idlen=htonl(id.size());//将id长度的大小计算并转化为网络字节序
            std::string result;
            result.reserve(alllen+lenFieldsLength);
            result.append((char*)&nall,lenFieldsLength);//第一个加全部的大小
            result.append((char*)&mtype,mtypeFieldsLength);//第二个家mtype的大小
            result.append((char*)&idlen,idlenFieldsLength);//第三个加id的大小
            result.append(id);//string无需转化为网络字节序,因为字符只占一个字节
            result.append(body);
            return result;
        }
        private:
        //消息头部,存储了整个报文的总长度值
        const size_t lenFieldsLength=4;
        //消息类型放在第二位
        const size_t mtypeFieldsLength=4;
        //消息ID的长度
        const size_t idlenFieldsLength=4;
        //只有消息类型和消息ID是不在body中的所以要放到外面来
    };

    class Protocolfactory{

        //包模板
        template<typename...Args>
        LVProtocol::ptr create(Args&& ...args)//折叠引用,让左值保持左值,右值保持右值
        {
            return std::make_shared<LVProtocol>(std::forward<Args>(args)...);
        }
    };
    class MuduoConnection:public BaseConnection
    {
        public:
        using ptr=std::shared_ptr<MuduoConnection>;
        MuduoConnection(const muduo::net::TcpConnectionPtr &conn
            ,const BaseProtocol::ptr& protocol):_protocol(protocol),_conn(conn)
        {}
        virtual void send(const BaseMessage::ptr& msg) override
        {
            std::string body=_protocol->serialize(msg);
            _conn->send(body);
        }
        virtual void shutdown()override
        {
            _conn->shutdown();
        }
        virtual bool connected()
        {
            return _conn->connected();
        }
        private:
        BaseProtocol::ptr _protocol;
        muduo::net::TcpConnectionPtr _conn;
    };

    class Connectionfactory
    {
        template<typename...Args>
        MuduoConnection::ptr create(Args&& ...args)
        {
            return std::make_shared<MuduoConnection>(std::forward<Args>(args)...);
        }
    };

    class MuduoServer:public BaseServer{
        public:
        using ptr=std::shared_ptr<MuduoServer>;
        private:
        const size_t maxDataSize=(1<<16);
        BaseProtocol::ptr _protocol;
        muduo::net::EventLoop _baseloop;
        muduo::net::TcpServer _server;
        std::mutex _mutex;
        std::unordered_map<muduo::net::TcpConnectionPtr,BaseConnection::ptr>hash;
    };
}