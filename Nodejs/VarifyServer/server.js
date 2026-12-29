const grpc = require('@grpc/grpc-js');
const { v4: uuidv4 } = require('uuid');
const message_proto = require('./proto');
const emailModule = require('./email');
const const_module = require('./const');

async function GetVarifyCode(call, callback) {
  // 打印接收到的请求中的 email 字段
  console.log('email is ', call.request.email);
  try {
    // 生成一个唯一的 id
    let uniqueId = uuidv4();
    console.log('uniqueId is ', uniqueId);
    let text_str = '您的验证码为 ' + uniqueId + '，请三分钟内完成注册';

    // 配置邮件选项,生成的 UUID 被放进邮件正文
    let mailOptions = {
      from: '3239261951@qq.com',
      to: call.request.email,
      subject: '验证码',
      text: text_str,
    };

    // 发送邮件
    let send_res = await emailModule.SendMail(mailOptions);
    console.log('send res is ', send_res);

    // 返回结果
    callback(null, {
      email: call.request.email,
      error: const_module.Errors.Success,
    });
  } catch (error) {
    console.log('catch error is ', error);
    callback(null, {
      email: call.request.email,
      error: const_module.Errors.Exception,
    });
  }
}

function main() {
  var server = new grpc.Server();
  // 将 VarifyService 服务添加到 gRPC 服务器，并指定 GetVarifyCode 方法的实现
  /*收到 VarifyService.GetVarifyCode 请求时，
  调用 JS 函数 GetVarifyCode(call, callback)*/
  server.addService(message_proto.VarifyService.service, {
    GetVarifyCode: GetVarifyCode,
  });

  // 绑定服务器地址和端口，并使用不安全的凭证（InsecureChannelCredentials）进行通信
  server.bindAsync(
    '0.0.0.0:50051',
    grpc.ServerCredentials.createInsecure(),
    () => {
      server.start();
      console.log('grpc server started');
    }
  );
}

main();
