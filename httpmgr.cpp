#include "httpmgr.h"

HttpMgr::HttpMgr() {
    //连接http请求和完成信号，信号槽机制保证队列消费
    connect(this, &HttpMgr::sig_http_finish, this, &HttpMgr::slot_http_finish);
}

HttpMgr::~HttpMgr()
{

}

void HttpMgr::PostHttpReq(QUrl url, QJsonObject json, ReqId req_id, Modules mod)
{
    //将json对象（邮箱）转换为字节数组
    QByteArray data = QJsonDocument(json).toJson();
    //创建网络请求
    QNetworkRequest request(url);
    
    //设置请求头，告诉服务器我们发送的是json数据,格式为application/json
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    //设置请求头，告诉服务器我们发送的数据长度
    request.setHeader(QNetworkRequest::ContentLengthHeader, QByteArray::number(data.length()));
   
    //使用shared_from_this()获取当前对象的智能指针，确保在异步操作中对象不会被销毁
    auto self = shared_from_this();
    //发送POST请求，返回一个QNetworkReply对象，用于接收服务器的响应
    QNetworkReply * reply = _manager.post(request, data);

    //连接QNetworkReply的finished信号，当请求完成时触发lambda函数
    QObject::connect(reply, &QNetworkReply::finished, [reply, self, req_id, mod](){
        //有错误
        if(reply->error() != QNetworkReply::NoError){
            qDebug() << reply->errorString();
            //发送信号通知完成，错误码为网络错误
            emit self->sig_http_finish(req_id, "", ErrorCodes::ERR_NETWORK, mod);
            reply->deleteLater();//释放reply对象，防止内存泄漏
            return;
        }

        //这里读取的通常是服务器返回的 JSON 文本，转成字符串
        QString res = reply->readAll();

        //发送信号通知完成
        emit self->sig_http_finish(req_id, res, ErrorCodes::SUCCESS,mod);
        reply->deleteLater();
        return;
    });
}

//槽函数处理http请求完成的信号  
// void HttpMgr::sig_http_finish(ReqId id, QString res, ErrorCodes err, Modules mod)
// {
//     if(mod == Modules::REGISTERMOD){
//         //发送信号通知指定模块http响应结束
//         emit sig_reg_mod_finish(id, res, err);
//     }
// }

void HttpMgr::slot_http_finish(ReqId id, QString res, ErrorCodes err, Modules mod)
{
    if(mod == Modules::REGISTERMOD){
        //发送信号通知指定模块http响应结束
        emit sig_reg_mod_finish(id, res, err);
    }
}