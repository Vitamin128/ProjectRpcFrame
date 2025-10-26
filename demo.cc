#include<iostream>
#include<string>
#include<jsoncpp/json/json.h>
using namespace std;
void serialize()
{
    // const char* name="小明";
    // int age=20;
    // const char* sex="男";
    // float score[3]={88,77.5,66};
    // Json::Value student;
    // student["姓名"]=name;
    // student["性别"]=sex;
    // student["年龄"]=age;
    // student["成绩"].append(score[0]);
    // student["成绩"].append(score[1]);
    // student["成绩"].append(score[2]);

    // Json::StreamWriterBuilder swb;
    // swb["emitUTF8"] = true;  
    // swb["indentation"] = "    ";
    // Json::StreamWriter* sw=swb.newStreamWriter();
    // sw->write(student,&std::cout);
    Json::Value obj;
    obj["name"]="刘备";
    string out=obj.toStyledString();
    cout<<out<<endl;
}
int main()
{
    serialize();
    return 0;
}