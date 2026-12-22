#include "myrpcchannel.h"
#include "rpcheader.pb.h"
#include <string>
#include "sys/types.h"
#include "sys/socket.h"
#include <errno.h>
#include <myrpcapplication.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netinet/in.h>
#include "myrpccontroller.h"
#include "zookeeperutil.h"

void MyrpcChannel::CallMethod(const google::protobuf::MethodDescriptor* method,
                    google::protobuf::RpcController* controller,
                    const google::protobuf::Message* request,
                    google::protobuf::Message* response,
                    google::protobuf::Closure* done) 
{
    

    const google::protobuf::ServiceDescriptor * sd=method->service();
    std::string service_name=sd->name();
    std::string method_name=method->name();

    //获取参数序列化字符串长度 args_size
    uint32_t args_size=0;
    std::string args_str;
    if(request->SerializeToString(&args_str))
    {
        args_size=args_str.size();
    }
    else
    {
        std::cout<<"serialize request error!"<<std::endl;
        controller->SetFailed("serialize request error!");
        return ;
    }

    //定义rpc的请求header
    myrpc::RpcHeader rpcheader;
    rpcheader.set_service_name(service_name);
    rpcheader.set_method_name(method_name);
    rpcheader.set_args_size(args_size);

    uint32_t header_size=0;
    std::string rpc_header_str;
    if(rpcheader.SerializeToString(&rpc_header_str))
    {
        header_size=rpc_header_str.size();
    }
    else
    {
        std::cout<<"serialize rpcheader error!"<<std::endl;
        controller->SetFailed("erialize rpcheader error!");
        return ;
    }

    //组织待发送的rpc请求字符串
    std::string send_rpc_str;
    send_rpc_str.insert(0,std::string((char*)&header_size,4));//header_size
    send_rpc_str+=rpc_header_str;//rpcheader
    send_rpc_str+=args_str;//args

    //打印调试信息
    std::cout<<"===================================================="<<std::endl;
    std::cout<<"header_size:"<<header_size<<std::endl;
    std::cout<<"rpc_header_str:"<<rpc_header_str<<std::endl;//这应该是二进制流
    std::cout<<"service_name:"<<service_name<<std::endl;
    std::cout<<"method_name:"<<method_name<<std::endl;
    std::cout<<"args_str:"<<args_str<<std::endl;
    std::cout<<"===================================================="<<std::endl;

    int clientfd=socket(AF_INET,SOCK_STREAM,0);//创建客户端socket
    if(clientfd==-1)
    {
        std::cout<<"create socket error! errno:"<<errno<<std::endl;
        char errtxt[512]={0};
        sprintf(errtxt,"create socket error! errno:%d",errno);
        controller->SetFailed(std::string(errtxt));
        return ;
    }


    // std::string ip=MyrpcApplication::GetInstance().GetConfig().Load("rpcserverip");
    // uint16_t port=atoi(MyrpcApplication::GetInstance().GetConfig().Load("rpcserverport").c_str());

    ZkClient zkCli;
    zkCli.Start();

    // /userservice/login
    std::string method_path="/"+service_name+"/"+method_name;
    std::string host_data=zkCli.GetData(method_path.c_str());
    if(host_data=="")
    {
        controller->SetFailed(method_path+"is not exist!");
        return ;
    }
    int idx=host_data.find(":");
    if(idx==-1)
    {
        controller->SetFailed(method_path+"address is invalid!");
        return ;
    }
    std::string ip=host_data.substr(0,idx);
    uint16_t port=atoi(host_data.substr(idx+1,host_data.size()-idx).c_str());

    struct sockaddr_in server_addr;
    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(port);
    
    server_addr.sin_addr.s_addr=inet_addr(ip.c_str());

    //连接rpc服务节点
    if(connect(clientfd,(sockaddr*)&server_addr,sizeof(server_addr))==-1)
    {
        std::cout<<"connect error! errno:"<<errno<<std::endl;
        close(clientfd);
        char errtxt[512]={0};
        sprintf(errtxt,"connect errno:%d",errno);
        controller->SetFailed(std::string(errtxt));
        exit(EXIT_FAILURE);
    }

    //发送rpc请求
    if(send(clientfd,send_rpc_str.c_str(),send_rpc_str.size(),0)==-1)
    {
        std::cout<<"send error! errno:"<<errno<<std::endl;
        close(clientfd);
        return ;
    }

    //接收rpc请求的响应值
    char recv_buf[1024]={0};
    int recv_size=0;
    if((recv_size=recv(clientfd,recv_buf,1024,0))==-1)
    {
        std::cout<<"recv error! errno:"<<errno<<std::endl;
        close(clientfd);
        return ;
    }

    
    if(!response->ParseFromArray(recv_buf,recv_size))
    {
        std::cout<<"parse error! response_str:"<<recv_buf<<std::endl;
        close(clientfd);
        return ;
    }

    close(clientfd);
}