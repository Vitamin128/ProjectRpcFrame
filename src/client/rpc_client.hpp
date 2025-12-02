#include"../common/dispatcher.hpp"
#include"requestor.hpp"
#include"rpc_caller.hpp"
#include"rpc_registry.hpp"

namespace gchrpc
{
    namespace client
    {
        class RegistryClient
        {
            public:
            using ptr=std::shared_ptr<RegistryClient>;
            RegistryClient(const std::string& ip,const int& port):
            _requestor(std::make_shared<Requestor>()),
            _dispatcher(std::make_shared<Dispatcher>()),
            _client(Clientfactory::create(ip,port)),
            _provider(std::make_shared<Provider>(_requestor))
            {
                auto req=std::bind(&Requestor::onResponse,_requestor.get(),std::placeholders::_1,std::placeholders::_2);
                _dispatcher->registerHandler<BaseMessage>(MType::RSP_SERVICE,req);
                auto dis=std::bind(&Dispatcher::OnMessage,_dispatcher.get(),std::placeholders::_1,std::placeholders::_2);
                _client->setMessageCallback(dis);
                _client->connect();
            }
            bool RegistryProvider(const std::string &method, const Address &host)
            {
                return _provider->registrymethod(_client->connection(),method,host);
            }
            private:
            Requestor::ptr _requestor;
            Dispatcher::ptr _dispatcher;
            BaseClient::ptr _client;
            Provider::ptr _provider;
        };

        class DiscoveryClient
        {
            public:
            using ptr=std::shared_ptr<DiscoveryClient>;
            DiscoveryClient(const std::string& ip,const int& port,const Discoverer::offlinefunction& offFunction)
            :_requestor(std::make_shared<Requestor>()),
            _discover(std::make_shared<Discoverer>(offFunction,_requestor)),
            _client(Clientfactory::create(ip,port)),
            _dispatcher(std::make_shared<Dispatcher>())
            {
                auto req=bind(&Discoverer::onServiceRequest,_discover.get(),std::placeholders::_1,std::placeholders::_2);
                _dispatcher->registerHandler<ServiceRequest>(MType::REQ_SERVICE,req);

                auto rep=bind(&Requestor::onResponse,_requestor.get(),std::placeholders::_1,std::placeholders::_2);
                _dispatcher->registerHandler<BaseMessage>(MType::RSP_SERVICE,rep);

                auto dis=bind(&Dispatcher::OnMessage,_dispatcher.get(),std::placeholders::_1,std::placeholders::_2);
                _client->setMessageCallback(dis);
                _client->connect();
            }

            bool ServiceDiscover(const std::string& method,Address& host)
            {
                return _discover->ServiceDiscover(_client->connection(),method,host);
            }
            private:
            Requestor::ptr _requestor;
            Discoverer::ptr _discover;
            // Requestor::ptr _requestor;
            BaseClient::ptr _client;
            Dispatcher::ptr _dispatcher;
        };



    }
}