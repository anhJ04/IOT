const mqtt = require("mqtt");

const MQTT_URL = "mqtt://localhost:1883";
const TOPIC_LDR = "smartlamp/ldr";
const NODERED = "http://localhost:1880";
const FIREBASE_BASE =
  "https://smart-lamp-9580a-default-rtdb.asia-southeast1.firebasedatabase.app";

// Lấy user đang đăng nhập từ Node-RED (store "file")
async function getCurrentUser() {
  if (process.env.LAMP_USER) return process.env.LAMP_USER;

  for (const store of ["file", "default"]) {
    try {
      const res = await fetch(
        `${NODERED}/context/global/currentUser?store=${store}`,
      );
      if (!res.ok) continue;
      const data = await res.json();
      if (data.msg) return data.msg;
    } catch (err) {
      console.error("Không gọi được Node-RED:", err.message);
      return null;
    }
  }
  return null;
}

async function pushToFirebase(user, brightness) {
  const url = `${FIREBASE_BASE}/users/${encodeURIComponent(user)}/readings.json`;
  const res = await fetch(url, {
    method: "POST",
    headers: { "Content-Type": "application/json" },
    body: JSON.stringify({ brightness, timestamp: Date.now() }),
  });
  if (!res.ok) {
    console.error("Firebase lỗi:", res.status, await res.text());
    return;
  }
  console.log(`Đã đẩy ${brightness}% cho user "${user}"`);
}

const client = mqtt.connect(MQTT_URL);

client.on("connect", () => {
  console.log("Đã kết nối MQTT, đang chờ", TOPIC_LDR);
  client.subscribe(TOPIC_LDR);
});

client.on("error", (err) => console.error("MQTT lỗi:", err.message));

client.on("message", async (topic, payload) => {
  const brightness = Number(payload.toString().trim());
  if (!Number.isFinite(brightness)) {
    console.warn("LDR không phải số:", payload.toString());
    return;
  }

  const user = await getCurrentUser();
  if (!user) {
    console.warn("Chưa có currentUser, hãy đăng nhập trên web trước");
    return;
  }

  await pushToFirebase(user, brightness);
});
