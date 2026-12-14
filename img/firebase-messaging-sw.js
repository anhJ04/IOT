importScripts(
  "https://www.gstatic.com/firebasejs/13.0.0/firebase-app-compat.js",
);

importScripts(
  "https://www.gstatic.com/firebasejs/13.0.0/firebase-messaging-compat.js",
);

firebase.initializeApp({
  apiKey: "AIzaSyCqGCfxfYqlla7eG2fZyZHUa5Rl1YYb5v4",
  authDomain: "smart-lamp-9580a.firebaseapp.com",
  projectId: "smart-lamp-9580a",
  storageBucket: "smart-lamp-9580a.firebasestorage.app",
  messagingSenderId: "1000818100136",
  appId: "1:1000818100136:web:51570d14cc9a3fcac17f9d",
});

const messaging = firebase.messaging();

messaging.onBackgroundMessage((payload) => {
  console.log("FCM Background Message:", payload);

  // Nếu FCM đã gửi notification payload,
  // trình duyệt sẽ tự hiển thị thông báo.
  if (payload.notification) return;

  const title = payload.data?.title || "Smart Lamp";
  const options = {
    body: payload.data?.body || "Có sự kiện mới từ Smart Lamp",
  };

  self.registration.showNotification(title, options);
});
