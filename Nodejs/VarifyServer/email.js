const nodemailer = require('nodemailer');
const config = require('./config');

const transport = nodemailer.createTransport({
  host: 'smtp.qq.com',
  port: 465,
  secure: true,
  auth: {
    user: config.email.user,
    pass: config.email.pass,
  },
});

function SendMail(mailOptions_) {
  return new Promise(function (resolve, reject) {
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
