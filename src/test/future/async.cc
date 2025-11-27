#include<iostream>
#include<future>
#include<thread>
#include<unistd.h>
#include<string>
// int func(int input)
// {
//     sleep(5);
//     return input*2;
// }

// int main()
// {
//     std::future<int>num=std::async(std::launch::async,func,10);
    
//     std::cout<<num.get()<<std::endl;
// }
void worker_thread(std::promise<std::string>&& p)
{

}

int main()
{
    std::promise<std::string> promise;

    std::future<std::string>future=promise.get_future();

    std::thread t(worker_thread,std::move(promise));

    std::cout<<"主线程等待异步的结果....."<<std::endl;

}