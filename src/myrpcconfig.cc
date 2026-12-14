#include "myrpcconfig.h"
#include <iostream>

//负责解析加载配置文件
void MyrpcConfig::LoadConfigFile(const char *config_file)
{
    FILE *pf=fopen(config_file,"r");
    if(pf==nullptr)
    {
        std::cout<<config_file<<"is not exist!"<<std::endl;
        exit(EXIT_FAILURE);
    }

    while(!feof(pf))
    {
        char buf[512]={0};
        fgets(buf,512,pf);

        //去掉前面多余的空格
        std::string read_buf(buf);
        Trim(read_buf);

        if(read_buf[0]=='#' || read_buf.empty())
        {
            continue;
        }

        int idx=read_buf.find('=');
        if(idx == -1)
        {
            //配置项不合法
            continue;
        }

        std::string key;
        std::string value;
        key=read_buf.substr(0,idx);
        Trim(key);

        int endidx=read_buf.find('\n',idx);
        value=read_buf.substr(idx+1,endidx-idx-1);

        Trim(value);

        m_configMap.insert({key,value});
    }

}

//查询配置信息
std::string MyrpcConfig::Load(const std::string &key)
{
    auto it = m_configMap.find(key);
    if(it==m_configMap.end())
    {
        return "";
    }
    return it->second;
}

//去掉字符串前后的空格
void MyrpcConfig::Trim(std::string &src_buf)
{
    int idx=src_buf.find_first_not_of(' ');//找到第一个不是空格的索引
    if(idx!=-1)
    {
        src_buf=src_buf.substr(idx,src_buf.size()-idx);
    }
    //去掉后面多余的空格
    idx=src_buf.find_last_not_of(' ');
    if(idx!=-1)
    {
        src_buf=src_buf.substr(0,idx+1);
    }
}