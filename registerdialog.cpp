#include "registerdialog.h"
#include "ui_registerdialog.h"
#include "global.h"
#include "QRegularExpression"
#include "httpmgr.h"

registerDialog::registerDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::registerDialog)
{
    ui->setupUi(this);

    ui->pass_Edit->setEchoMode(QLineEdit::Password);
    ui->confirm_Edit->setEchoMode(QLineEdit::Password);

    ui->err_tip->setProperty("state","normal");
    repolish(ui->err_tip);

    //1. 发送者HttpMgr::GetInstance().get()    2. 信号&HttpMgr::sig_reg_mod_finish
    //3. 接收者this：接收信号的对象指针           4. 槽&registerDialog::slot_reg_mod_finish收到信号后要执行的槽函数
    //谁接收谁就来负责监听
    connect(HttpMgr::GetInstance().get(), &HttpMgr::sig_reg_mod_finish, this, &registerDialog::slot_reg_mod_finish);
    //get()是shared_ptr的一个方法，返回指针

    initHttpHandlers();
}

registerDialog::~registerDialog()
{
    delete ui;
}

//注册获取验证码回包逻辑
void registerDialog::initHttpHandlers()
{
    
    _handlers.insert(ReqId::ID_GET_VARIFY_CODE, [this](QJsonObject jsonObj){
        
        //解析json对象，获取error字段
        int error = jsonObj["error"].toInt();
        if(error != ErrorCodes::SUCCESS){
            showTip(tr("参数错误"),false);
            return;
        }
        auto email = jsonObj["email"].toString();
        showTip(tr("验证码已发送到邮箱，注意查收"), true);
        qDebug()<< "email is " << email ;
    });
}


void registerDialog::on_get_code_clicked()
{
    //验证邮箱的地址正则表达式
    auto email = ui->email_edit->text();//拿到输入框里的邮箱地址
    // 邮箱地址的正则表达式
    QRegularExpression regex(R"((\w+)(\.|_)?(\w*)@(\w+)(\.(\w+))+)");
    //hasMatch()返回 bool，true表示匹配成功；false格式不对
    bool match = regex.match(email).hasMatch(); // 执行正则表达式匹配
    if(match){
        //发送http请求获取验证码
        QJsonObject json_obj;//定义一个键值对形式的变量
        json_obj["email"] = email;
        
        //发送http请求获取验证码
        HttpMgr::GetInstance()->PostHttpReq(QUrl(gate_url_prefix+"/get_varifycode"),
                                            json_obj, ReqId::ID_GET_VARIFY_CODE,Modules::REGISTERMOD);
    }else{
        //提示邮箱不正确
        showTip(tr("邮箱地址不正确"),false);
    }
}

void registerDialog::showTip(QString str, bool b_ok)
{
    if(b_ok){
        ui->err_tip->setProperty("state","normal");
    }else{
        ui->err_tip->setProperty("state","err");
    }

    ui->err_tip->setText(str);

    repolish(ui->err_tip);
}

void registerDialog::slot_reg_mod_finish(ReqId id, QString res, ErrorCodes err)
{
    if(err != ErrorCodes::SUCCESS){
        showTip(tr("网络请求错误"),false);
        return;
    }

    // 解析 JSON 字符串,res需转化为QByteArray
    QJsonDocument jsonDoc = QJsonDocument::fromJson(res.toUtf8());
    //json解析错误
    if(jsonDoc.isNull()){
        showTip(tr("json解析错误"),false);
        return;
    }

    //json解析错误
    if(!jsonDoc.isObject()){
        showTip(tr("json解析错误"),false);
        return;
    }

    QJsonObject jsonObj = jsonDoc.object();//jsonDoc.object() 把文档转成 QJsonObject（键值对）
    //
    _handlers[id](jsonDoc.object()); 


    //调用对应的逻辑
    return;
}
