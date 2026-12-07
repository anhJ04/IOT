#ifndef CONFIG_H
#define CONFIG_H

// ===================== CHÂN KẾT NỐI =====================
#define PIN_BUTTON 27   // Nút nhấn: 1 chân -> GPIO27, chân đối diện -> GND (dùng INPUT_PULLUP)
#define PIN_LED 26      // LED: GPIO26 -> điện trở 220R -> LED(+) ; LED(-) -> GND
#define PIN_LDR 34      // LDR: 3V3 -> LDR -> GPIO34 -> 10k -> GND (GPIO34 thuộc ADC1, dùng được cùng WiFi)
#define PIN_BUZZER 25   // Buzzer: GPIO25 -> buzzer(+) ; buzzer(-) -> GND

// 0 = buzzer chủ động (có mạch dao động, chỉ cần HIGH/LOW)
// 1 = buzzer thụ động (cần phát xung tần số)
#define BUZZER_PASSIVE 0
#define BUZZER_FREQ 2000      // Hz, chỉ dùng khi BUZZER_PASSIVE = 1
#define BUZZER_RING_MS 2000   // thời gian kêu mỗi lần bấm RING

// ===================== MQTT TOPICS =====================
// !!! PHẢI TRÙNG với topic trong flows.json của Node-RED. Sửa lại cho khớp nếu khác. !!!
// ESP32 -> Node-RED (publish)
#define TOPIC_BUTTON     "smartlamp/button"      // trạng thái đèn sau mỗi lần bấm nút: "ON"/"OFF"  (chức năng 1)
#define TOPIC_LDR        "smartlamp/ldr"         // độ sáng môi trường, số 0-100 (%)                (chức năng 3, 6)
#define TOPIC_EVENT      "smartlamp/event"       // sự kiện: "dark", "led_on", "led_off"            (chức năng 5)
#define TOPIC_STATUS     "smartlamp/status"      // "online"/"offline" (retained + LWT)             (chức năng 5)
// Node-RED -> ESP32 (subscribe)
#define TOPIC_LED_SET    "smartlamp/led/set"     // "ON"/"OFF"/"TOGGLE"                             (chức năng 2)
#define TOPIC_BUZZER_SET "smartlamp/buzzer/set"  // bất kỳ payload nào (vd "RING") -> kêu           (chức năng 4)

// ===================== THAM SỐ =====================
#define LDR_DARK_PERCENT   25   // dưới mức này coi là "tối"
#define LDR_BRIGHT_PERCENT 40   // trên mức này coi là "sáng" (lớn hơn DARK để tránh nhấp nháy)
#define LDR_PUBLISH_MS     2000 // chu kỳ gửi giá trị ánh sáng
#define DEBOUNCE_MS        50   // chống dội nút
#define MQTT_RETRY_MS      5000 // thời gian thử kết nối lại MQTT

#endif