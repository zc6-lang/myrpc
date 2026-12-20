#include <iostream>
#include "myrpcapplication.h"
#include "myrpcchannel.h"
#include "user.pb.h"
#include "myrpccontroller.h"
#include "logger.h"

int main(int argc,char **argv)
{
    LOG_INFO("first log test!");
    MyrpcApplication::Init(argc,argv);

    //调用远程发布的rpc请求方法Login
    fixbug::UserServiceRpc_Stub stub(new MyrpcChannel());
    //rpc方法的请求参数
    fixbug::LoginRequest request;
    request.set_name("zhang san");
    request.set_pwd("123456");
    //rpc方法的响应
    fixbug::LoginResponse response;

    MyrpcController controller;//为了获取rpc方法在调用过程中的请求信息

    //发起rpc方法的调用，同步的rpc调用过程 MyrpcChannel::callmethod
    stub.Login(&controller,&request,&response,nullptr);

    if(controller.Failed())//如果rpc方法调用失败了
    {
        std::cout<<controller.ErrorText()<<std::endl;
    }
    else
    {
            //调用完成,阻塞等待
        if(response.result().errcode()==0)
        {
            std::cout<<"rpc login response success:"<<response.sucess()<<std::endl;
        }
        else
        {
            std::cout<<"rpc login response error:"<<response.result().errmsg()<<std::endl;
        }
    }

    
    
    return 0;
}