#include<iostream>
#include<functional>
using namespace std;
class temp
{
	public:
	void func1(int num)
	{
		cout<<"你好,世界!!!!!!!:"<<num<<endl;
	}
	private:
};
void func(int num)
{
	cout<<"Hello,World:"<<num<<endl;
}
int main()
{
	// using ptr=std::function<void(int)>;
	// // ptr obj=func;
	// temp tmp1;
	// ptr obj=std::bind(&temp::func1,tmp1,std::placeholders::_1);
	// obj(1000);
	using ptr=std::function<void(int)>;
	temp tmp1;
	ptr func=[&tmp1](int num){
		tmp1.func1(num);
	};
	func(250);

}
