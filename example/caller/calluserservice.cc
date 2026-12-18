#include <iostream>
#include "myrpcapplication.h"
#include "myrpcchannel.h"
#include "user.pb.h"

int main(int argc,char **argv)
{
    MyrpcApplication::Init(argc,argv);

    //调用远程发布的rpc请求方法Login
    fixbug::UserServiceRpc_Stub stub(new MyrpcChannel());
    //rpc方法的请求参数
    fixbug::LoginRequest request;
    request.set_name("zhang san");
    request.set_pwd("123456");
    //rpc方法的响应
    fixbug::LoginResponse response;
    //发起rpc方法的调用，同步的rpc调用过程 MyrpcChannel::callmethod
    stub.Login(nullptr,&request,&response,nullptr);

    //调用完成,阻塞等待
    if(response.result().errcode()==0)
    {
        std::cout<<"rpc login response success:"<<response.sucess()<<std::endl;
    }
    else
    {
        std::cout<<"rpc login response error:"<<response.result().errmsg()<<std::endl;
    }
    
    return 0;
}