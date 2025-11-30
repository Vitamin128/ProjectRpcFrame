#include "../common/net.hpp"
#include "../common/message.hpp"

#include <set>

namespace gchrpc
{
    namespace server
    {
        class ProviderManager
        {
        public:
            using ptr = std::shared_ptr<ProviderManager>;
            struct Provider
            {
                using ptr = std::shared_ptr<Provider>;
                std::mutex _mutex;
                Address host;
                std::vector<std::string> methods;
                BaseConnection::ptr conn;
                Provider(const BaseConnection::ptr &NewConn, const Address &NewHost) : conn(NewConn), host(NewHost)
                {
                }
                void AppendMethod(const std::string &method)
                {
                    std::unique_lock<std::mutex> lock(_mutex);
                    methods.push_back(method);
                }
            };
            void addprovider(const BaseConnection::ptr &newconn, const Address &newhost, const std::string &newmethod)
            {
                Provider::ptr newprovider;
                {
                    std::unique_lock<std::mutex> lock(_mutex);
                    if (_conns.find(newconn) == _conns.end())
                    {
                        newprovider = std::make_shared<Provider>(newconn, newhost);
                        _conns[newconn] = newprovider;
                    }
                    else
                    {
                        newprovider = _conns[newconn];
                    }
                    std::set<Provider::ptr> &s1 = _providers[newmethod];
                    s1.insert(newprovider);
                }
                newprovider->AppendMethod(newmethod);
            }

            Provider::ptr GetProvider(const BaseConnection::ptr &conn)
            {
                {
                    std::unique_lock<std::mutex> lock(_mutex);
                    auto it = _conns.find(conn);
                    if (it != _conns.end())
                    {
                        return it->second;
                    }
                    return nullptr;
                }
            }
            void DelProvider(const BaseConnection::ptr &conn)
            {
                std::unique_lock<std::mutex> lock(_mutex);
                auto it = _conns.find(conn);
                if (it == _conns.end())
                {
                    return;
                }

                for (auto &item : it->second->methods)
                {
                    _providers[item].erase(it->second);
                }
                _conns.erase(conn);
                return;
            }

            std::vector<Address> HostMethod(const std::string &method)
            {
                std::unique_lock<std::mutex> lock(_mutex);
                auto it = _providers.find(method);
                if (it == _providers.end())
                {
                    return std::vector<Address>();
                }
                std::vector<Address> ret;
                for (auto &item : it->second)
                {
                    ret.push_back(item->host);
                }
                return ret;
            }

        private:
            std::mutex _mutex;
            std::unordered_map<std::string, std::set<Provider::ptr>> _providers;
            std::unordered_map<BaseConnection::ptr, Provider::ptr> _conns;
        };

        class DiscovererManager
        {
        public:
            using ptr = std::shared_ptr<DiscovererManager>;
            struct Discoverer
            {
                using ptr = std::shared_ptr<Discoverer>;
                std::mutex _mutex;
                std::vector<std::string> methods;
                BaseConnection::ptr conn;
                Discoverer(const BaseConnection::ptr newconn) : conn(newconn) {}
                void AddMethod(const std::string &newmethod)
                {
                    std::unique_lock<std::mutex> lock(_mutex);
                    methods.push_back(newmethod);
                }
            };
            Discoverer::ptr AddDiscoverer(const BaseConnection::ptr &conn, const std::string &newmethod)
            {
                Discoverer::ptr newdiscoverer;
                // std::unique_lock<std::mutex>lock(_mutex);
                {
                    std::unique_lock<std::mutex> lock(_mutex);
                    auto it = conns.find(conn);
                    if (it == conns.end())
                    {
                        newdiscoverer = std::make_shared<Discoverer>(conn);
                        conns[conn] = newdiscoverer;
                    }
                    else
                    {
                        newdiscoverer = it->second;
                    }

                    std::set<Discoverer::ptr> &set1 = discoverers[newmethod];
                    set1.insert(newdiscoverer);
                }
                newdiscoverer->AddMethod(newmethod);
                return newdiscoverer;
            }
            void DelDiscoverer(BaseConnection::ptr &conn)
            {
                {
                    std::unique_lock<std::mutex> lock(_mutex);
                    auto it = conns.find(conn);
                    if (it == conns.end())
                    {
                        ILOG("不存在对应的连接");
                        return;
                    }
                    else
                    {
                        Discoverer::ptr discover = it->second;
                        auto &vec = discover->methods;
                        for (auto &meg : vec)
                        {
                            discoverers[meg].erase(discover);
                        }
                    }
                    conns.erase(conn);
                }
            }

            void onlinenotify(const std::string &method, const Address &host)
            {
                notify(method,host,ServiceOptype::SERVICE_ONLINE);
            }
            void offlinenotify(const std::string &method, const Address &host)
            {
                notify(method,host,ServiceOptype::SERVICE_OFFLINE);
            }
        private:
            void notify(const std::string &method, const Address &host, const ServiceOptype &optype)
            {
                std::set<Discoverer::ptr> it1;
                {
                    std::unique_lock<std::mutex> lock(_mutex);
                    auto it = discoverers.find(method);
                    if (it == discoverers.end())
                    {
                        return;
                    }
                    it1 = it->second;
                }

                ServiceRequest::ptr msg_svr = MessageFactory::create<ServiceRequest>();
                msg_svr->setHost(host);
                msg_svr->setId(UUID::uuid());
                msg_svr->setMethod(method);
                msg_svr->setOptype(optype);

                for (auto &item : it1)
                {
                    item->conn->send(msg_svr);
                }
                return;
            }

            std::unordered_map<std::string, std::set<Discoverer::ptr>> discoverers;
            // std::unordered_map<std::string,std::set<BaseConnection::ptr>> discoverers;
            // std::unordered_map<std::string,std::vector<Discoverer>> discoverers;
            std::unordered_map<BaseConnection::ptr, Discoverer::ptr> conns;
            std::mutex _mutex;
        };

        class PDManager
        {
            public:
            using ptr=std::shared_ptr<PDManager>;
            PDManager():_providers(std::make_shared<ProviderManager>()),_discovers(std::make_shared<DiscovererManager>())
            {}

            private:
            void Errorresponse(const BaseConnection::ptr& conn,const ServiceRequest::ptr& sep)
            {
                ServiceResponse::ptr msg_rep=MessageFactory::create<ServiceResponse>();
                msg_rep->setId(sep->rid());
                msg_rep->setRCode(Rcode::RCODE_INVALID_OPTYPE);
                msg_rep->setoptype(ServiceOptype::SERVICE_UNKNOW);
                conn->send(msg_rep);
            }

            void Registryresponse(const BaseConnection::ptr& conn,const ServiceRequest::ptr& sep)
            {
                ServiceResponse::ptr msg_rep=MessageFactory::create<ServiceResponse>();
                msg_rep->setId(sep->rid());
                msg_rep->setRCode(Rcode::RCODE_OK);
                msg_rep->setoptype(ServiceOptype::SERVICE_REGISTRY);
                conn->send(msg_rep);
            }

            void Discoverresponse(const BaseConnection::ptr& conn,const ServiceRequest::ptr& sep)
            {
                ServiceResponse::ptr msg_rep=MessageFactory::create<ServiceResponse>();
                msg_rep->setId(sep->rid());
                msg_rep->setoptype(ServiceOptype::SERVICE_DISCOVERY);
                std::vector<Address> hosts=_providers->HostMethod(sep->method());
                if(hosts.empty())
                {
                    msg_rep->setRCode(Rcode::RCODE_NOT_FOUND_SERVICE);
                    conn->send(msg_rep);
                    return;
                }
                msg_rep->setHost(hosts);
                msg_rep->setRCode(Rcode::RCODE_OK);
                msg_rep->setMethod(sep->method());
                conn->send(msg_rep);
                
            }

            ProviderManager::ptr _providers;
            DiscovererManager::ptr _discovers;
        };
    }
}