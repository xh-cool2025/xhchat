#include "Cserver.h"
#include <iostream>
#include "HttpConnection.h"


CServer::CServer(boost::asio::io_context& ioc, unsigned short& port) :_ioc(ioc),
_acceptor(ioc, tcp::endpoint(tcp::v4(), port)),_socket(ioc) {

}

/*
1.执行 _acceptor.async_accept(...)：
开始等待连接，然后立刻返回；lambda 里的代码还没执行。
2.此时客户端连接到服务器。
3.Asio 调用 lambda，并把错误码传给 ec。
4.如果连接成功，if (ec) 不成立，于是执行后面：
*/
  
void CServer::Start()
{
    auto self = shared_from_this();
    //异步等待连接
    _acceptor.async_accept(_socket, [self](beast::error_code ec) {
        try {
            //出错则放弃这个连接，继续监听新链接
            if (ec) {
                self->Start();
                return;
            }

            //连接成功后，创建HpptConnection类管理新连接
            std::make_shared<HttpConnection>(std::move(self->_socket))->Start();
            //继续监听
            self->Start();
        }
        catch (std::exception& exp) {
            std::cout << "exception is " << exp.what() << std::endl;
            self->Start();
        }
    });
}
