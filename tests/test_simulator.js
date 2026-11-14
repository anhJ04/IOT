const https = require("https");

const FIREBASE_URL =
  "https://smart-lamp-9580a-default-rtdb.asia-southeast1.firebasedatabase.app/users/h/readings.json";

function sendMockData() {
  // Tạo ngẫu nhiên độ sáng từ 10% đến 95%
  const brightness = Math.floor(Math.random() * 85) + 10;
  const payload = JSON.stringify({
    brightness: brightness,
    timestamp: Date.now(),
  });

  const url = new URL(FIREBASE_URL);
  const options = {
    hostname: url.hostname,
    path: url.pathname,
    method: "POST",
    headers: {
      "Content-Type": "application/json",
      "Content-Length": payload.length,
    },
  };

  const req = https.request(options, (res) => {
    let data = "";
    res.on("data", (chunk) => {
      data += chunk;
    });
    res.on("end", () => {
      console.log(
        `✅ Đã đẩy dữ liệu giả lập thành công: Độ sáng = ${brightness}%`,
        JSON.parse(data),
      );
    });
  });

  req.on("error", (error) => {
    console.error("❌ Lỗi khi đẩy dữ liệu:", error);
  });

  req.write(payload);
  req.end();
}

// Chạy giả lập gửi dữ liệu mẫu mỗi 5 giây
setInterval(sendMockData, 5000);
console.log(
  "🚀 Đang chạy bộ giả lập cảm biến Smart Lamp (Gửi dữ liệu lên Firebase mỗi 5s)...",
);
