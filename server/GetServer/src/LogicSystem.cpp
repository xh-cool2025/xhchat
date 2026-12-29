#include "VarifyGrpcClient.h"
#include"LogicSystem.h"
#include"HttpConnection.h"

void LogicSystem::RegGet(std::string url, HttpHandler handler) {
    _get_handlers.insert(make_pair(url, handler));
}

void LogicSystem::RegPost(std::string url, HttpHandler handler) {
    _post_handlers.insert(make_pair(url, handler));
}

LogicSystem::LogicSystem() {
    
    RegGet("/get_test", [](std::shared_ptr<HttpConnection> connection) {
        beast::ostream(connection->_response.body()) << "receive get_test req"<<std::endl;
        int i = 0;
        for (auto& elem : connection->_get_params) {
            i++;
            beast::ostream(connection->_response.body()) << "param" << i << " key is " << elem.first;
            beast::ostream(connection->_response.body()) << ", " <<  " value is " << elem.second << std::endl;
        }
    });

    //对验证码请求，识别到它是 POST；
    //把请求路径（如 /get_varifycode）交给 LogicSystem 查找对应处理函数*/
    //RegPost 注册路由
    RegPost("/get_varifycode", [](std::shared_ptr<HttpConnection> connection) {
    auto body_str = boost::beast::buffers_to_string(connection->_request.body().data());
    std::cout << "receive body is " << body_str << std::endl;
    //设置响应的内容类型为 JSON
    connection->_response.set(http::field::content_type, "text/json");
    Json::Value root;//创建一个 JSON 对象，后续用于组织返回给客户端的数据。
    Json::Reader reader;//创建 JsonCpp 的 JSON 解析器
    Json::Value src_root;//供解析器存放客户端发来的 JSON
    //使用 JsonCpp 解析客户端发来的 JSON 数据
    bool parse_success = reader.parse(body_str, src_root);

    
    if (!parse_success) {
        std::cout << "Failed to parse JSON data!" << std::endl;
        root["error"] = ErrorCodes::Error_Json;
        std::string jsonstr = root.toStyledString();
        beast::ostream(connection->_response.body()) << jsonstr;
        return true;
    }

    //从解析后的 JSON 中提取 email 字段
    auto email = src_root["email"].asString();
    //使用Grpc调用 VerifyGrpcClient 的 GetVarifyCode 方法获取验证码
    message::GetVarifyRsp rsp = VerifyGrpcClient::GetInstance()->GetVarifyCode(email);
    std::cout << "email is " << email <<std::endl;
    root["error"] = rsp.error();
    root["email"] = src_root["email"];
    std::string jsonstr = root.toStyledString();

    //将组织好的 JSON 响应写入 HTTP 响应体，并返回给客户端
    beast::ostream(connection->_response.body()) << jsonstr;
    return true;
    });
}

LogicSystem::~LogicSystem() {}

bool LogicSystem::HandleGet(std::string path, std::shared_ptr<HttpConnection> con) {
    if (_get_handlers.find(path) == _get_handlers.end()) {
        return false;
    }

    _get_handlers[path](con);
    return true;
}


bool LogicSystem::HandlePost(std::string path, std::shared_ptr<HttpConnection> con) {
    //
    if (_post_handlers.find(path) == _post_handlers.end()) {
        return false;
    }
    /*从 map 中取出键为 path 的处理函数。把 con 作为参数传给这个函数并调用它。*/
    _post_handlers[path](con);
    return true;
}



