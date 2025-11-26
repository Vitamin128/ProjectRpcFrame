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

            //指向自身的指针类型
            using ptr=std::shared_ptr<ServiceDescribe>;

            //服务的回调函数
            using ServiceCallBack=std::function<void(const Json::Value&,Json::Value&)>;

            //参数类型描述
            using ParamsDescribe=std::pair<std::string,VType>;

            //Success
            //构造服务函数
            ServiceDescribe(std::string&& mname,std::vector<ParamsDescribe>&& desc,
            VType vtype,ServiceCallBack&& handler):
            method_name(std::move(mname)),call_back(std::move(handler)),
            params_desc(std::move(desc)),return_type(vtype)
            {}

            //Success
            //返回函数名
            const std::string& method()
            {
                return method_name;
            }

            //success
            //校验参数的字段名,并且字段对应的Value类型是否相同
            bool paramCheck(const Json::Value& params)
            {
                for(auto& desc:params_desc)
                {
                    if(!params.isMember(desc.first))
                    {
                        ELOG("参数成员校验失败,存在缺失的参数:%s",desc.first.c_str());
                        return false;
                    }
                    if(!check(desc.second,params[desc.first]))
                    {
                        ELOG("参数校验失败,存在错误的类型参数:%s",desc.first.c_str());
                        return false;
                    }
                }
                return true;
            }

            //success
            bool call(const Json::Value& params,Json::Value& result)
            {
                call_back(params,result);
                if(!rtypeCheck(result))
                {
                    ELOG("返回参数类型校验失败");
                    return false;
                }
                return true;
            }
            private:

            //success
            //校验返回值类型是否相同
            bool rtypeCheck(const Json::Value&val)
            {
                return check(return_type,val);
            }

            //success
            //校验VTye是否对应基准值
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
            std::string method_name; //服务函数名
            ServiceCallBack call_back; //服务函数
            std::vector<ParamsDescribe> params_desc; //函数的参数
            VType return_type; //函数的返回类型
        };


        class ServiceDescribeFactory
        {
            public:

            //Success
            void SetMethodName(const std::string& method_name)
            {
                _method_name=method_name;
            }

            //Success
            void SetServiceDescribe(const ServiceDescribe::ServiceCallBack&& callback)
            {
                _callback=std::move(callback);    
            }

            //Success
            void SetParamsDesc(const std::string& param,VType vtype)
            {
                _params_desc.push_back({param,vtype});
            }

            //Success
            void SetReturnVtype(VType vtype)
            {
                _return_vtype=vtype;
            }

            //Success
            ServiceDescribe::ptr build()
            {
                return std::make_shared<ServiceDescribe>
                (std::move(_method_name),std::move(_params_desc)
                ,_return_vtype,std::move(_callback));
            }
            private:
            std::string _method_name;
            ServiceDescribe::ServiceCallBack _callback;
            std::vector<ServiceDescribe::ParamsDescribe>_params_desc;
            VType _return_vtype;
        };
        
        class ServiceManager
        {
            public:
            using ptr=std::shared_ptr<ServiceManager>;
            //success
            void insert(const ServiceDescribe::ptr& service)
            {
                std::unique_lock<std::mutex>lock(_mutex);
                _services[service->method()]=service;
            }
            //success
            ServiceDescribe::ptr select(const std::string& servicename)
            {
                std::unique_lock<std::mutex>lock(_mutex);
                auto it=_services.find(servicename);
                if(it==_services.end())
                {
                    ELOG("服务未发现");
                    // return ServiceDescribe::ptr();
                    return nullptr;
                }
                return it->second;
            }
            //success
            void remove(const std::string& servicename)
            {
                std::unique_lock<std::mutex>lock(_mutex);
                _services.erase(servicename);
            }
            private:
            std::mutex _mutex;
            std::unordered_map<std::string,ServiceDescribe::ptr>_services;
        };

        class RpcRouter
        {
            public:
            using ptr=std::shared_ptr<RpcRouter>;

            //success
            RpcRouter():_service_manager(std::make_shared<ServiceManager>()){}

            //success
            void onRpcRequest(const BaseConnection::ptr& conn,RpcRequest::ptr& request)
            {
                auto it=_service_manager->select(request->method());
                if(it==nullptr)
                {
                    ELOG("不存在对应请求的方法:%s",request->method().c_str());
                    return response(conn,request,Json::Value(),Rcode::RCODE_NOT_FOUND_SERVICE);
                }

                bool ret=it->paramCheck(request->params());
                if(ret==false)
                {
                    ELOG("参数校验错误");
                    return response(conn,request,Json::Value(),Rcode::RCODE_INVALID_PARAMS);
                }

                Json::Value result;
                bool ret1=it->call(request->params(),result);
                if(ret1==false)
                {
                    ELOG("返回值错误");
                    return response(conn,request,Json::Value(),Rcode::RCODE_INTERNAL_ERROR);
                }

                return response(conn,request,result,Rcode::RCODE_OK);
            }

            //success
            void registerMethod(const ServiceDescribe::ptr& service)
            {
                _service_manager->insert(service);
            }
            private:

            //success
            void response(const BaseConnection::ptr& conn,const RpcRequest::ptr& rqs
                ,const Json::Value& body,Rcode rcode)
                {
                    RpcResponse::ptr rep=std::dynamic_pointer_cast
                    <RpcResponse>(MessageFactory::create(MType::RSP_RPC));
                    rep->setId(rqs->rid());
                    rep->setMType(MType::RSP_RPC);
                    rep->setRCode(rcode);
                    rep->setResult(body);
                    conn->send(rep);
                }
            ServiceManager::ptr _service_manager;
        };
    }
}