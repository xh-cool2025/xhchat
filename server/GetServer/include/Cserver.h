#pragma once
#include <string>
#include "const.h"

namespace beast = boost::beast;         // from <boost/beast.hpp>
namespace http = beast::http;           // from <boost/beast/http.hpp>
namespace net = boost::asio;            // from <boost/asio.hpp>
using tcp = boost::asio::ip::tcp;       // from <boost/asio/ip/tcp.hpp>

class CServer:public std::enable_shared_from_this<CServer>
{
public:
    CServer(boost::asio::io_context& ioc, unsigned short& port);
    void Start();
private:
    tcp::acceptor  _acceptor;//服务器的 TCP 接受器，负责监听端口、等待客户端连接。
    net::io_context& _ioc;
    boost::asio::ip::tcp::socket   _socket;//服务端的 TCP 套接字，负责与客户端进行通信的通道。
};
