#include<iostream>
#include<json/json.h>
#include<json/value.h>
#include<json/reader.h>
#include "const.h"
#include"Cserver.h"
#include "ConfigMgr.h"

int main()
{
    //定义配置文件
     ConfigMgr gCfgMgr;
     //读取配置文件
     std::string gate_port_str = gCfgMgr["GateServer"]["Port"];
     //将字符串转换为无符号短整型
     unsigned short gate_port = std::stoi(gate_port_str.c_str());

     //创建服务器
    try
    {
        
        unsigned short port = static_cast<unsigned short>(8080);
        //创建io_context对象
        net::io_context ioc{ 1 };
        //创建信号集对象，用于处理终止信号
        boost::asio::signal_set signals(ioc, SIGINT, SIGTERM);
        
        //这个 lambda 就是作为参数传给 signals.async_wait 的。
        // 它相当于告诉 async_wait：“等信号发生后，请调用这段代码。
        signals.async_wait([&ioc](const boost::system::error_code& error, int signal_number) {

            //如果发生错误，直接返回
            if (error) {
                return;
            }
            //停止io_context对象
            ioc.stop();
            });
        //创建服务器对象，并启动服务器
        std::make_shared<CServer>(ioc, port)->Start();
        //输出服务器启动信息
        std::cout << "GetServer start listen on port " << port << std::endl;
        
        //运行io_context对象
        ioc.run();
    }
    //捕获异常并输出错误信息
    catch (std::exception const& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return EXIT_FAILURE;
    }
}
