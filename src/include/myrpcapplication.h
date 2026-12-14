#pragma once

#include "myrpcconfig.h"

// myrpc框架的初始化类，提供框架的初始化
class MyrpcApplication
{
public:
    static void Init(int argc,char **argv);
    static MyrpcApplication& GetInstance();
    static MyrpcConfig& GetConfig();
private:
    static MyrpcConfig m_config;

    MyrpcApplication(){}
    MyrpcApplication(const MyrpcApplication&) = delete;
    MyrpcApplication(MyrpcApplication&&) = delete;
};