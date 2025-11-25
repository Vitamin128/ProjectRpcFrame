using namespace std;
#include<iostream>
#include<memory>
int main()
{
    // int* ptr1=15;
    int num=15;
    shared_ptr<int>ptr=make_shared<int>(50);

    cout<<(*ptr)++<<endl;
    cout<<(*ptr)<<endl;
}