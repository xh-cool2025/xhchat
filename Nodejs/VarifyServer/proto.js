const path = require('path');
const grpc = require('@grpc/grpc-js');
const protoLoader = require('@grpc/proto-loader');

const packageDefinition = protoLoader.loadSync(
  path.join(__dirname, 'message.proto'),
  {
    keepCase: true,
    longs: String,
    enums: String,
    defaults: true,
    oneofs: true,
  }
);

const loaded = grpc.loadPackageDefinition(packageDefinition);
// 把 message 包里的导出提到顶层，方便 server.js 直接用 message_proto.VarifyService
module.exports = Object.assign({}, loaded, loaded.message || {});
