#include <iostream>
#include <string>
#include "user.pb.h"
#include "myrpcapplication.h"
#include "rpcprovider.h"

/*
UserService原来是一个本地服务，提供了两个进程内的本地方法，Login和GetFriendLists
*/

class UserService : public fixbug::UserServiceRpc //服务的发布者
{
public:
    bool Login(std::string name,std::string pwd)
    {
        std::cout<<"doing local service: Login"<<std::endl;
        std::cout<<"name:"<<name<<"pwd:"<<pwd<<std::endl;
        return true;
    }

    //重写基类的虚函数，此方法由框架调用，服务提供者必须重写基类的rpc方法
    void Login(::google::protobuf::RpcController* controller,
                       const ::fixbug::LoginRequest* request,
                       ::fixbug::LoginResponse* response,
                       ::google::protobuf::Closure* done)
    {
        //框架上报了请求参数LoginRequest,应用获取相应数据做本地业务
        std::string name=request->name();
        std::string pwd=request->pwd();

        //做本地业务
        bool login_result=Login(name,pwd);

        //把响应写入 ，包括错误码，错误消息，返回值
        fixbug::ResultCode *code=response->mutable_result();
        code->set_errcode(0);
        code->set_errmsg("");
        response->set_sucess(login_result);

        //执行回调操作  执行响应消息的序列化和网络发送
        done->Run();
    }
};

int main(int argc,char **argv)
{
    //调用框架的初始化操作
    MyrpcApplication::Init(argc,argv);

    //provider是一个rpc网络服务对象，把UserService对象发布到rpc节点上
    RpcProvider provider;
    provider.NotifyService(new UserService());

    //启动一个rpc服务的发布节点 ,Run以后，进程进入阻塞状态，等待远程的rpc请求
    provider.Run();

    return 0;
}