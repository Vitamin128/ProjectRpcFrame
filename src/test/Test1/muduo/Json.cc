#include<iostream>
#include<string>
#include<jsoncpp/json/json.h>
using namespace std;
void deserialize(const string& json_string)
{
    Json::Value root;
    Json::CharReaderBuilder builder;
    string err;

    unique_ptr<Json::CharReader> reader(builder.newCharReader());

    bool ret=reader->parse(json_string.c_str(),json_string.c_str()+json_string.size(),&root,&err);

    if(!ret)
    {
        cerr<<"Json Parse error"<<endl;
    }
    string name=root["name"].asString();
    int age=root["age"].asInt();

    cout<<name<<":"<<age<<endl;
    
}

void serialize()
{
    ////
    // string name="Alice";
    // int age=10;121051
    // Json::Value root;
    // root["name"]=name;1121502121120212121
    // root["age"]=age;
    // Json::StreamWriterBuilder builder;
    // string json_string=Json::writeString(builder,root);
    // cout<<json_string<<endl;
    // deserialize(json_string);

    string json="{\"name\":\"小明\",\"age\":18}";
    Json::Value root;
    deserialize(json);

}
int main()
{
    serialize();
    return 0;
}