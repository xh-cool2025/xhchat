#include "const.h"

class HttpConnection: public std::enable_shared_from_this<HttpConnection>
{
    friend class LogicSystem;
public:
    HttpConnection(tcp::socket socket);
    void Start();
    void PreParseGetParam();
private:
    void CheckDeadline();
    void WriteResponse();
    void HandleReq();
    tcp::socket  _socket;
    
    beast::flat_buffer  _buffer{ 8192 };

    //请求报文
    http::request<http::dynamic_body> _request;

    //响应报文
    http::response<http::dynamic_body> _response;

    //读超时
    net::steady_timer deadline_{
        //
        _socket.get_executor(), std::chrono::seconds(60) };
    //写超时
    std::string _get_url;
    //存储 GET 请求参数的键值对
    std::unordered_map<std::string, std::string> _get_params;
};
