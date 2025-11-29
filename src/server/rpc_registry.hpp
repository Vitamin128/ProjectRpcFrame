#include"../common/net.hpp"
#include"../common/message.hpp"

#include<set>

namespace gchrpc
{
    namespace server
    {
        class ProviderManager
        {
            public:
            using ptr=std::shared_ptr<ProviderManager>;
            struct Provider
            {
                using ptr=std::shared_ptr<Provider>;
                std::mutex _mutex;
                Address host;
                std::vector<std::string>methods;
                BaseConnection::ptr conn;
                Provider(const BaseConnection::ptr& NewConn,const Address& NewHost):conn(NewConn),host(NewHost)
                {}
                void AppendMethod(const std::string& method)
                {
                    std::unique_lock<std::mutex>lock(_mutex);
                    methods.push_back(method);
                }
            };
            void addprovider(const BaseConnection::ptr& newconn,const Address& newhost,const std::string& newmethod)
            {
                Provider::ptr newprovider;
                {
                    std::unique_lock<std::mutex>lock(_mutex);
                    if(_conns.find(newconn)==_conns.end())
                    {
                        newprovider=std::make_shared<Provider>(newconn,newhost);
                        _conns[newconn]=newprovider;
                    }
                    else
                    {
                        newprovider=_conns[newconn];
                    }
                    std::set<Provider::ptr>& s1=_providers[newmethod];
                    s1.insert(newprovider);
                }
                newprovider->AppendMethod(newmethod);
            }

            Provider::ptr GetProvider(const BaseConnection::ptr& conn)
            {
                {
                    std::unique_lock<std::mutex>lock(_mutex);
                    auto it=_conns.find(conn);
                    if(it!=_conns.end())
                    {
                        return it->second;
                    }
                    return nullptr;
                }
            }
            void DelProvider(const BaseConnection::ptr& conn)
            {
                std::unique_lock<std::mutex>lock(_mutex);
                auto it=_conns.find(conn);
                if(it==_conns.end())
                {
                    return;
                }

                for(auto& item:it->second->methods)
                {
                    _providers[item].erase(it->second);
                }
                _conns.erase(conn);
                return;
                
            }

            std::vector<Address> HostMethod(const std::string& method)
            {
                std::unique_lock<std::mutex>lock(_mutex);
                auto it=_providers.find(method);
                if(it==_providers.end())
                {
                    return std::vector<Address>();
                }
                std::vector<Address>ret;
                for(auto& item:it->second)
                {
                    ret.push_back(item->host);
                }
                return ret;
            }
            private:
            std::mutex _mutex;
            std::unordered_map<std::string,std::set<Provider::ptr>>_providers;
            std::unordered_map<BaseConnection::ptr,Provider::ptr> _conns;


        };

        class DiscovererManager
        {
            public:
            using ptr=std::shared_ptr<DiscovererManager>;
            private:
            std::unordered_map<std::string,> discoverers;
            std::unordered_map<BaseConnection::ptr,>
        };
    }
}