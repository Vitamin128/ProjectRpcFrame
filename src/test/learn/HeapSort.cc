#include<iostream>
#include<vector>
void Swap(int& a,int& b)
{
    int temp=a;
    a=b;
    b=temp;
}

void ShiftSite(std::vector<int>&array,int start,int end)
{
    int parent=start,child=parent*2+1;
    while(child<=end)
    {
        if(child+1<=end&&array[child+1]>array[child])
        {
            child=child+1;
        }
        if(array[parent]<array[child])
        {
            Swap(array[child],array[parent]);
            parent=child;
            child=parent*2+1;
        }
        else
        {
            break;
        }
    }
}

void HeapSort(std::vector<int>& array)
{
    int end=array.size()-1;
    int mid=array.size()/2-1;

    for (int i = mid; i >= 0; i--)
    {
        ShiftSite(array,i,end); 
    }
    for(int i=end;i>0;i--)
    {
        Swap(array[0],array[end]);
        ShiftSite(array,0,--end);
    }
}

int main()
{
    std::vector<int> array({100,50,30,100,5,60,80,40,20,70,15,25,65,45,45,35});

    HeapSort(array);
    for(int i=0;i<array.size();i++)
    {
        std::cout<<array[i]<<std::endl;
    }
}