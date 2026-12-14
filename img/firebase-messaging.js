const firebaseConfig = {
  apiKey: "AIzaSyCqGCfxfYqlla7eG2fZyZHUa5Rl1YYb5v4",
  authDomain: "smart-lamp-9580a.firebaseapp.com",
  databaseURL:
    "https://smart-lamp-9580a-default-rtdb.asia-southeast1.firebasedatabase.app",
  projectId: "smart-lamp-9580a",
  storageBucket: "smart-lamp-9580a.firebasestorage.app",
  messagingSenderId: "1000818100136",
  appId: "1:1000818100136:web:51570d14cc9a3fcac17f9d",
  measurementId: "G-EKVYN4K5HB",
};

// Khởi tạo Firebase
if (!firebase.apps.length) {
  firebase.initializeApp(firebaseConfig);
}

const messaging = firebase.messaging();

const VAPID_KEY =
  "BIj7brNP282mZXjpETQXrHqayq5vM6DVRzpM-0rlfk_R814xWEiQvWUzSSJCpdkdo0t-i_94qOHmtGY5nSvAMCY";

// Đăng ký nhận thông báo
async function enableSmartLampNotifications() {
  try {
    if (!("Notification" in window)) {
      alert("Trình duyệt không hỗ trợ thông báo.");
      return;
    }

    const permission = await Notification.requestPermission();

    if (permission !== "granted") {
      alert("Bạn chưa cấp quyền thông báo.");
      return;
    }

    // Đăng ký Service Worker
    const registration = await navigator.serviceWorker.register(
      "/firebase-messaging-sw.js",
    );

    // Lấy FCM Token
    const token = await messaging.getToken({
      vapidKey: VAPID_KEY,
      serviceWorkerRegistration: registration,
    });

    if (!token) {
      alert("Không lấy được FCM Token.");
      return;
    }

    // Gửi Token về Node-RED để lưu SQLite
    const response = await fetch("/api/fcm-token", {
      method: "POST",
      credentials: "same-origin",
      headers: {
        "Content-Type": "application/json",
      },
      body: JSON.stringify({ token: token }),
    });

    const result = await response.json();

    if (!response.ok || !result.success) {
      throw new Error(result.message || "Không lưu được FCM Token.");
    }

    alert("Đăng ký và lưu thông báo thành công!");
  } catch (error) {
    console.error("FCM Error:", error);
    alert("Đăng ký thất bại: " + error.message);
  }
}

// Nhận thông báo khi website đang mở
messaging.onMessage(async (payload) => {
  console.log("FCM Message:", payload);

  const title =
    payload.notification?.title || payload.data?.title || "Smart Lamp";

  const body =
    payload.notification?.body || payload.data?.body || "Có sự kiện mới.";

  if (Notification.permission === "granted") {
    const registration = await navigator.serviceWorker.getRegistration("/");

    if (registration) {
      await registration.showNotification(title, { body });
    }
  }
});

// Cho phép nút HTML gọi hàm
window.enableSmartLampNotifications = enableSmartLampNotifications;
