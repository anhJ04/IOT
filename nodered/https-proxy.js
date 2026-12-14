const https = require("https");
const httpProxy = require("http-proxy");
const fs = require("fs");
const path = require("path");

const proxy = httpProxy.createProxyServer({
    target: "http://127.0.0.1:1880",
    changeOrigin: true,
    ws: true
});

proxy.on("error", (err, req, res) => {
    console.error("Proxy error:", err.message);
    if (res && !res.headersSent) {
        res.writeHead(502);
        res.end("Node-RED is unavailable");
    }
});

const server = https.createServer({
    key: fs.readFileSync(path.join(__dirname, "smartlamp-key.pem")),
    cert: fs.readFileSync(path.join(__dirname, "smartlamp-cert.pem"))
}, (req, res) => {
    proxy.web(req, res);
});

server.on("upgrade", (req, socket, head) => {
    proxy.ws(req, socket, head);
});

server.listen(8443, "0.0.0.0", () => {
    console.log("Smart Lamp HTTPS: https://192.168.1.213:8443");
});
