#include <memory>
#include <mutex>
#include <iostream>
/******************************************************************************
 *
 * @file       singleton.h
 * @brief      XXXX Function
 *
 * @author     网络请求类要做成一个单例类，
 * 这样方便在任何需要发送http请求的时候调用，我们先实现单例类,
 * @date       2026/12/03
 * @history
 *****************************************************************************/
using namespace std;

template <typename T>
class Singleton {

protected:
    Singleton() = default;
    Singleton(const Singleton<T>&) = delete;
    Singleton& operator=(const Singleton<T>& st) = delete;

    static std::shared_ptr<T> _instance;//类内声明一个静态成员变量

public:
    static std::shared_ptr<T> GetInstance() {
        static std::once_flag s_flag;
        std::call_once(s_flag, [&]() {
            _instance = shared_ptr<T>(new T);
        });

        return _instance;
    }
    void PrintAddress() {
        std::cout << _instance.get() << endl;
    }
    ~Singleton() {
        std::cout << "this is singleton destruct" << std::endl;
    }
};

template <typename T>
std::shared_ptr<T> Singleton<T>::_instance = nullptr;//类外初始化