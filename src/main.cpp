#define BLINKER_WIFI
#define BLINKER_PRINT Serial

#include <Arduino.h>
#include <Blinker.h>
#include <ESP8266WiFi.h>

// === 修改这里为你的实际配置 ===
char auth[] = "66a02e21ddf6";    // Blinker 设备密钥
char ssid[] = "mao";          // WiFi 名称
char pswd[] = "88888888";      // WiFi 密码
// ==============================

const int LED_PIN = LED_BUILTIN;
BlinkerButton Button1("btn-led");

void button1_callback(const String & state) {
    BLINKER_LOG("Button state: ", state);
    
    if (state == BLINKER_CMD_ON) {
        digitalWrite(LED_PIN, LOW);
        Button1.print("on");
        Serial.println("LED turned ON");
    } 
    else if (state == BLINKER_CMD_OFF) {
        digitalWrite(LED_PIN, HIGH);
        Button1.print("off");
        Serial.println("LED turned OFF");
    }
}

void setup() {
    // 初始化串口
    Serial.begin(115200);
    delay(100);
    Serial.println("\n\n=== ESP8266 Blinker Project ===");
    Serial.println("Version: 1.0");
    Serial.println("-----------------------------");

    // 初始化 LED 引脚
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, HIGH);  // 默认关闭
    Serial.println("LED pin initialized");

    // 连接 WiFi
    Serial.print("Connecting to WiFi: ");
    Serial.println(ssid);
    
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, pswd);

    int retryCount = 0;
    const int maxRetries = 20;
    
    while (WiFi.status() != WL_CONNECTED && retryCount < maxRetries) {
        delay(500);
        Serial.print(".");
        retryCount++;
    }

    Serial.println();
    
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("WiFi Connected!");
        Serial.print("IP Address: ");
        Serial.println(WiFi.localIP());
        Serial.print("RSSI: ");
        Serial.println(WiFi.RSSI());
    } else {
        Serial.println("WiFi Connection Failed!");
        Serial.println("Please check your WiFi SSID and password.");
        return;
    }

    // 初始化 Blinker
    Serial.println("\nInitializing Blinker...");
    Blinker.begin(auth, ssid, pswd);
    Button1.attach(button1_callback);
    
    Serial.println("Blinker initialized successfully!");
    Serial.println("Waiting for app connection...");
    Serial.println("-----------------------------");
}

void loop() {
    Blinker.run();

    // 每10秒打印一次状态
    static uint32_t lastStatusTime = 0;
    if (millis() - lastStatusTime >= 10000) {
        Serial.print("[Status] WiFi: ");
        Serial.println(WiFi.status() == WL_CONNECTED ? "Connected" : "Disconnected");
        Serial.print("[Status] Blinker: ");
        Serial.println(Blinker.connected() ? "Connected" : "Disconnected");
        lastStatusTime = millis();
    }
}