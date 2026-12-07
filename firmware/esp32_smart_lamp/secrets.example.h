#pragma once
// Copy file này thành secrets.h rồi điền thông tin thật. KHÔNG commit secrets.h.

#define WIFI_SSID "TEN_WIFI"
#define WIFI_PASSWORD "MAT_KHAU_WIFI"

// IP LAN của máy đang chạy Mosquitto (xem bằng ipconfig), KHÔNG dùng localhost
#define MQTT_HOST "192.168.1.100"
#define MQTT_PORT 1883
#define MQTT_USER ""   // để trống nếu broker cho phép anonymous
#define MQTT_PASS ""
#define MQTT_CLIENT_ID "smartlamp-esp32"