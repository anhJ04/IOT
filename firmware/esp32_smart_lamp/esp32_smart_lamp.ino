/*
  Smart Lamp - ESP32 firmware
  Chức năng: 1 nút nhấn | 2 LED | 3 LDR | 4 Buzzer | 5 sự kiện/trạng thái (cho FCM)
  Thư viện cần cài: "PubSubClient" (Nick O'Leary)
*/
#include <WiFi.h>
#include <PubSubClient.h>
#include "config.h"
#include "secrets.h"

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

bool ledOn = false;
bool autoMode = true;   // tự bật khi tối, tự tắt khi sáng
bool isDark = false;

// nút nhấn
bool btnStable = HIGH;
bool btnLastRead = HIGH;
unsigned long btnLastChange = 0;

// buzzer
bool buzzerActive = false;
unsigned long buzzerUntil = 0;
#define BUZZER_RING_MS 1000
unsigned long lastLdrPublish = 0;
unsigned long lastMqttTry = 0;

// ---------------- Buzzer ----------------
void buzzerWrite(bool on) {
#if BUZZER_PASSIVE
  #if ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcWriteTone(PIN_BUZZER, on ? BUZZER_FREQ : 0);
  #else
    ledcWriteTone(0, on ? BUZZER_FREQ : 0);
  #endif
#else
  digitalWrite(PIN_BUZZER, on ? HIGH : LOW);
#endif
}

void startRing() {
  buzzerActive = true;
  buzzerUntil = millis() + BUZZER_RING_MS;
  buzzerWrite(true);
  Serial.println("BUZZER -> ON");
}

// ---------------- LED ----------------
void setLed(bool on) {
  if (ledOn == on) return;
  ledOn = on;
  digitalWrite(PIN_LED, on ? HIGH : LOW);
  Serial.printf("LED -> %s\n", on ? "ON" : "OFF");
  if (mqtt.connected()) mqtt.publish(TOPIC_EVENT, on ? "led_on" : "led_off");
}

// ---------------- LDR ----------------
int readBrightnessPercent() {
  long sum = 0;
  for (int i = 0; i < 16; i++) sum += analogRead(PIN_LDR);
  int raw = sum / 16;                    // 0..4095, càng sáng giá trị càng cao
  return constrain(map(raw, 0, 4095, 0, 100), 0, 100);
}

void handleLdr() {
  if (millis() - lastLdrPublish < LDR_PUBLISH_MS) return;
  lastLdrPublish = millis();

  int pct = readBrightnessPercent();
  if (mqtt.connected()) {
    char buf[8];
    snprintf(buf, sizeof(buf), "%d", pct);
    mqtt.publish(TOPIC_LDR, buf);
  }

  // phát hiện chuyển trạng thái tối/sáng (có trễ)
  if (!isDark && pct < LDR_DARK_PERCENT) {
    isDark = true;
    Serial.println("Moi truong TOI");

    if (mqtt.connected()) {
        mqtt.publish(TOPIC_EVENT, "dark_detected");
    }

    if (autoMode) setLed(true);

} else if (isDark && pct > LDR_BRIGHT_PERCENT) {
    isDark = false;
    Serial.println("Moi truong SANG");

    if (mqtt.connected()) {
        mqtt.publish(TOPIC_EVENT, "bright_detected");
    }

    if (autoMode) setLed(false);
}
  Serial.printf("LDR: %d%%\n", pct);
}

// ---------------- Nút nhấn ----------------
void handleButton() {
  bool reading = digitalRead(PIN_BUTTON);
  if (reading != btnLastRead) {
    btnLastRead = reading;
    btnLastChange = millis();
  }
  if (millis() - btnLastChange > DEBOUNCE_MS && reading != btnStable) {
    btnStable = reading;
    if (btnStable == LOW) {   
      buzzerWrite(true);   // vừa nhấn xuống
      digitalWrite(PIN_BUZZER, HIGH);
      setLed(!ledOn);
      if (mqtt.connected()) mqtt.publish(TOPIC_BUTTON, ledOn ? "ON" : "OFF");
      delay(50);
      buzzerWrite(false);
    }
  }
}

// ---------------- MQTT ----------------
void onMessage(char* topic, byte* payload, unsigned int len) {
  String msg;
  for (unsigned int i = 0; i < len; i++) msg += (char)payload[i];
  msg.trim();
  msg.toUpperCase();
  Serial.printf("MQTT [%s] %s\n", topic, msg.c_str());

  if (strcmp(topic, TOPIC_LED_SET) == 0) {
    if (msg == "ON" || msg == "1" || msg == "TRUE") setLed(true);
    else if (msg == "OFF" || msg == "0" || msg == "FALSE") setLed(false);
    else if (msg == "TOGGLE") setLed(!ledOn);
  } else if (strcmp(topic, TOPIC_BUZZER_SET) == 0) {
    startRing();
  }
}


bool connectWifi() {
  Serial.println("\n========== WIFI CONNECT ==========");
  Serial.printf("SSID: %s\n", WIFI_SSID);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(1000);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long startTime = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - startTime < 20000) {

    delay(1000);

    Serial.printf(
      "Connecting... %lu s | Status: %d\n",
      (millis() - startTime) / 1000,
      WiFi.status()
    );
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("WIFI CONNECTED!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    Serial.println("==================================");
    return true;
  }

  Serial.println("WIFI CONNECTION FAILED!");
  Serial.printf("Final status: %d\n", WiFi.status());
  Serial.println("==================================");

  return false;
}



void ensureMqtt() {
  if (mqtt.connected()) return;
  if (WiFi.status() != WL_CONNECTED) {
    if (millis() - lastMqttTry > MQTT_RETRY_MS) {
      lastMqttTry = millis();
      WiFi.reconnect();
    }
    return;
  }
  if (millis() - lastMqttTry < MQTT_RETRY_MS) return;
  lastMqttTry = millis();

  Serial.print("Ket noi MQTT...");
  bool ok;
  if (strlen(MQTT_USER) > 0)
    ok = mqtt.connect(MQTT_CLIENT_ID, MQTT_USER, MQTT_PASS, TOPIC_STATUS, 1, true, "offline");
  else
    ok = mqtt.connect(MQTT_CLIENT_ID, NULL, NULL, TOPIC_STATUS, 1, true, "offline");

  if (ok) {
    Serial.println("OK");
    mqtt.publish(TOPIC_STATUS, "online", true);
    mqtt.subscribe(TOPIC_LED_SET);
    mqtt.subscribe(TOPIC_BUZZER_SET);
    mqtt.publish(TOPIC_BUTTON, ledOn ? "ON" : "OFF");   // đồng bộ trạng thái ban đầu lên web
  } else {
    Serial.printf("that bai, rc=%d\n", mqtt.state());
  }
}

// ---------------- setup / loop ----------------
void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("=== NEW FIRMWARE STARTED ===");

  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);

  pinMode(PIN_BUTTON, INPUT_PULLUP);
  pinMode(PIN_LDR, INPUT);

  analogReadResolution(12);

#if BUZZER_PASSIVE
  #if ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcAttach(PIN_BUZZER, BUZZER_FREQ, 8);
  #else
    ledcSetup(0, BUZZER_FREQ, 8);
    ledcAttachPin(PIN_BUZZER, 0);
  #endif
#else
  pinMode(PIN_BUZZER, OUTPUT);
#endif

  buzzerWrite(false);

  bool wifiConnected = connectWifi();

  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setCallback(onMessage);

  // Serial.println("BUZZER TEST ON");
  // digitalWrite(PIN_BUZZER, HIGH);
  // delay(2000);

  Serial.println("BUZZER TEST OFF");
  digitalWrite(PIN_BUZZER, LOW);

  if (wifiConnected) {
    Serial.println("WiFi ready. MQTT will connect in loop.");
  } else {
    Serial.println("WiFi unavailable. Will retry later.");
  }
}

void loop() {
  ensureMqtt();
  mqtt.loop();

  handleButton();
  handleLdr();

  if (buzzerActive && millis() > buzzerUntil) {
    buzzerActive = false;
    buzzerWrite(false);
  }
}