#include"../common/net.hpp"
#include"../common/message.hpp"
namespace gchrpc
{
    namespace server
    {
        enum class VType
        {
            BOOL=0,
            INTEGRAL,
            NUMERIC,
            STRING,
            ARRAY,
            OBJECT,
        };
        class ServiceDescribe
        {
            public:
            using ptr=std::shared_ptr<ServiceDescribe>;
            using ServiceCallBack=std::function<void(const Json::Value&,Json::Value&)>;
            using ParamsDescribe=std::pair<std::string,VType>;
            ServiceDescribe(std::string&& mname,std::vector<ParamsDescribe>&& desc,
            VType vtype,ServiceCallBack&& handler):
            method_name(std::move(mname)),call_back(std::move(handler)),
            params_desc(std::move(desc)),return_type(vtype)
            {}
            const std::string& method()
            {
                return method_name;
            }

            bool paramCheck(const Json::Value& params)
            {
                for(auto& desc:params_desc)
                {
                    if(params.isMember())
                }
            }

            private:
            bool rtypeCheck(const Json::Value&val)
            {
                check(return_type,val);
            }
            bool check(VType vtype,const Json::Value& val)
            {
                switch (vtype)
                {
                    case VType::STRING: return val.isString();
                    case VType::ARRAY: return val.isArray();
                    case VType::BOOL: return val.isBool();
                    case VType::INTEGRAL: return val.isIntegral();
                    case VType::OBJECT: return val.isObject();
                    case VType::NUMERIC: return val.isNumeric();
                }
                return false;
            }
            std::string method_name;
            ServiceCallBack call_back;
            std::vector<ParamsDescribe> params_desc;
            VType return_type;
        };

        class SDescribeFactory
        {
            public:
            static ServiceDescribe::ptr create();
        };
        
        class ServiceManager
        {
            public:
            using ptr=std::shared_ptr<ServiceManager>;
            ServiceDescribe::ptr create();
            ServiceDescribe::ptr select();
            void move();
            private:
            std::mutex _mutex;
            std::unordered_map<std::string,ServiceDescribe::ptr>_services;
        };

        class RpcRouter
        {
            public:
            using ptr=std::shared_ptr<RpcRouter>;
            void onRpcRequest(const BaseConnection::ptr& conn,RpcRequest::ptr& request)
            {

            }
            void registerMethod(const ServiceDescribe& service);
            private:
            ServiceManager::ptr _service_manager;
        };
    }
}