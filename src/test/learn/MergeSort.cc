#include<iostream>
// #include<string>
// #include <arpa/inet.h>
// #include<muduo/net/EventLoop.h>
#include<muduo/net/InetAddress.h>
#include<muduo/net/TcpServer.h>
#include<muduo/net/TcpConnection.h>
#include<muduo/net/Buffer.h>
#include<muduo/net/TcpClient.h>
#include<muduo/net/EventLoopThread.h>
// #include"fields.hpp"
// #include"message.hpp"
// #include"abstract.hpp"
// #include"abstract.hpp"
#include<unordered_map>
#include<mutex>
#include<vector>

void BackSort(std::vector<int>& v1,int left,int right)
{
    if(left>=right)
    {
        return;
    }
    int mid=left+(right-left)/2;
    BackSort(v1,left,mid);
    BackSort(v1,mid+1,right);
    int CurLeft=left;
    int CurRight=mid+1;
    std::vector<int>temp;
    while(CurLeft<=mid && CurRight<=right)
    {
        if(v1[CurLeft]<=v1[CurRight])
        {
            temp.push_back(v1[CurLeft]);
            CurLeft++;
        }
        else
        {
            temp.push_back(v1[CurRight]);
            CurRight++;
        }
    }
    while (CurLeft<=mid)
    {
        temp.push_back(v1[CurLeft]);
        CurLeft++;
    }
    while (CurRight<=right)
    {
        temp.push_back(v1[CurRight]);
        CurRight++;
    }
    for(int i=0;i<temp.size();i++)
    {
        v1[left+i]=temp[i];
    }
}
int main()
{
    std::vector<int> v({8,6,4,8,2,7,3,9,1,5,26,5,6,87,51,69,50,41,2,3,8,10});
    BackSort(v,0,v.size()-1);
    for(int i=0;i<v.size();i++)
    {
        std::cout<<v[i]<<std::endl;
    }
    std::cout<<v.size()<<std::endl;
}