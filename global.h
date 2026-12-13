#ifndef GLOBAL_H
#define GLOBAL_H

#include <QWidget>
#include <functional>
#include <QNetworkReply>
#include "QStyle"
#include <QDir>
#include <QSettings>

extern QString gate_url_prefix;

extern std::function<void(QWidget*)> repolish; //function<>内部存储一个对象（函数），方便调用

enum ReqId{
    ID_GET_VARIFY_CODE = 1001, //获取验证码
    ID_REG_USER = 1002, //注册用户
};

enum ErrorCodes{
    SUCCESS = 0,
    ERR_JSON = 1, //Json解析失败
    ERR_NETWORK = 2,
};

enum Modules{
    REGISTERMOD = 0,
};
#endif // GLOBAL_H
