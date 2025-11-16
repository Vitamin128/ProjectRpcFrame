#include<stdio.h>
#include<ctime>
#include<iostream>
#include"detail.hpp"
#include<string>
using namespace gchrpc;
// int main()
// {
//     std::time_t now=std::time(nullptr);
//     std::tm*local=std::localtime(&now);
//     std::cout
//     <<"NOW TIME:"<<"YEARS:"
//     <<1900+local->tm_year<<"MONTH:"
//     <<local->tm_mon+1<<"DAYS:"
//     <<local->tm_mday<<"HOURS:"
//     <<local->tm_hour<<"MINITER:"
//     <<local->tm_min<<"SECOND:"
//     <<local->tm_sec<<std::endl;
// }

// #define LOG(format,msg){\
//     time_t t=time(NULL);\
//     struct tm* lt=localtime(&t);\
//     char time_tmp[32]={0};\
//     strftime(time_tmp,31,"%m-%d %T",lt);\
//     printf("[%s][%s:%d]:" format "\n",time_tmp,__FILE__,__LINE__,msg);\
// }
// int main()
// {
//     printf("dasdasd" "dadasdasd""DASDASDAS");
//     LOG("%d",99);
//     return 0;
// }

// #define LOG(format,...){\
//     time_t t=time(NULL);\
//     struct tm* lt=localtime(&t);\
//     char time_tmp[32]={0};\
//     strftime(time_tmp,31,"%m-%d %T",lt);\
//     printf("[%s][%s:%d]:" format "\n",time_tmp,__FILE__,__LINE__,##__VA_ARGS__);\
// }
int main()
{
    // printf("dasdasd" "dadasdasd""DASDASDAS");
    // LOG("12545454");
    // return 0;
    // gchrpc::UUID UD;
    // // gch::UUID UD;
    // for(int i=0;i<10;i++)
    // std::cout<<UD.uuid()<<std::endl;
    Json::Value root;
    root["甘初豪"]=55;
    root["班级"]=16;
    root["成绩"]=123;
    JSON JS;
    std::string str;
    JS.serialize(root,str);
    std::cout<<str<<std::endl;
    Json::Value ret;

    JS.unserialize(str,ret);

    std::cout<<ret<<std::endl;
}