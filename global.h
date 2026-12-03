#ifndef GLOBAL_H
#define GLOBAL_H

#include <QWidget>
#include <functional>
#include "QStyle"
extern std::function<void(QWidget*)> repolish; //function<>内部存储一个对象（函数），方便调用

#endif // GLOBAL_H
