const nodemailer = require('nodemailer');
const config = require('./config');

// 创建一个 nodemailer 传输器对象，配置 SMTP 服务器信息
const transport = nodemailer.createTransport({
  host: 'smtp.qq.com',//服务器名字  
  port: 465,
  secure: true,
  auth: {
    user: config.email.user,
    pass: config.email.pass,
  },
});

// 发送邮件的函数，返回一个 Promise 对象
function SendMail(mailOptions_) {
  return new Promise(function (resolve, reject) {
    //发送
    transport.sendMail(mailOptions_, function (error, info) {
      if (error) {
        console.log(error);
        reject(error);
      } else {
        console.log('邮件已成功发送：' + info.response);
        resolve(info.response);
      }
    });
  });
}

module.exports.SendMail = SendMail;
