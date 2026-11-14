const path = require("path");
module.exports = {
  // Cấu hình cổng chạy Node-RED (mặc định 1880)
  uiPort: process.env.PORT || 1880,
  flowFile: "flows.json",
  // Khai báo thư viện toàn cục để dùng trong Function Node (đã có bcryptjs)
  functionGlobalContext: {
    bcrypt: require("bcryptjs"),
  },

  // Thư mục lưu trữ dữ liệu của user
  userDir: __dirname,

  // Cấu hình bảo mật dashboard hoặc flow nếu cần
  exportGlobalContextKeys: false,
  httpStatic: path.join(__dirname, "../img"),

  logging: {
    console: {
      level: "info",
      metric: false,
      handler: (level) => (msg) => console.log(msg),
    },
  },
};
