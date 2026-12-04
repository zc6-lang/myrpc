#pragma once

// myrpc框架的初始化类，提供框架的初始化
class MyrpcApplication
{
public:
    static void Init(int argc,char **argv);
    static MyrpcApplication& GetInstance();
private:
    MyrpcApplication(){}
    MyrpcApplication(const MyrpcApplication&) = delete;
    MyrpcApplication(MyrpcApplication&&) = delete;
};