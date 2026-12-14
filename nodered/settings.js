const path = require("path");
module.exports = {
  uiPort: process.env.PORT || 1880,
  flowFile: "flows.json",

  functionGlobalContext: {
    bcrypt: require("bcryptjs"),
  },

  userDir: __dirname,
  exportGlobalContextKeys: false,
  httpStatic: path.join(__dirname, "../img"),

  contextStorage: {
    default: { module: "memory" },
    file: {
      module: "localfilesystem",
      config: { flushInterval: 1 },
    },
  },

  logging: {
    console: {
      level: "info",
      metric: false,
      handler: (level) => (msg) => console.log(msg),
    },
  },
};
