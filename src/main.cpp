// #include <Arduino.h>//接ard的api口
// #include <ESP8266WiFi.h>//WIFI的第三方库
// #include <ESP8266WebServer.h>//建立服务器，处理网页的请求

// //8266的板子建立wifi，名称和密码
// const char* ssid = "CYF_Test";
// const char* password = "12345678";

// ESP8266WebServer server(80); //http的端口80
// const int led = LED_BUILTIN; //默认引脚


// void handleRoot() 
// {
//   String html = "<h1>Control LED</h1>"; //1级标题
//   html += "<a href='/on'><button>ON</button></a >";
//   html += "<a href='/off'><button>OFF</button></a >";
//   server.send(200, "text/html", html);//状态码200  
//   //404
// }


// void setup() 
// {
//   //波特率看成语速
//   Serial.begin(115200);//波特率为115200
//   pinMode(led, OUTPUT); //将LED引脚设置为输出    
  
//   WiFi.softAP(ssid, password); //wifi设置名称和密码
//   Serial.println("WiFi Hotspot Started");
//   Serial.print("IP Address: ");
  
//   Serial.println(WiFi.softAPIP()); //192.168.4.1

//   server.on("/", handleRoot); 

//   server.on("/on", []() { digitalWrite(led, LOW); handleRoot(); });  
//   server.on("/off", []() { digitalWrite(led, HIGH); handleRoot(); }); 
  
//   server.begin(); 
// }

// void loop() {
//   server.handleClient(); 
// }


#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <LittleFS.h>

// 定义 WiFi 名称和密码
const char* ap_ssid = "CYF_ESP"; 
const char* ap_password = "12345678"; 

ESP8266WebServer server(80);

void handleRoot() {
    Serial.println("手机已访问，正在读取 index.html...");
    File file = LittleFS.open("/index.html", "r");
    if (!file) {
        server.send(404, "text/plain", "File not found! Please upload the data folder.");
        return;
    }
    server.streamFile(file, "text/html");
    file.close();
}

void setup() {
    Serial.begin(115200);
    delay(1000);
    Serial.println("\n正在启动...");

    // 1. 初始化 LittleFS
    if (!LittleFS.begin()) {
        Serial.println("LittleFS 挂载失败！请检查是否已通过插件上传数据。");
    } else {
        Serial.println("LittleFS 挂载成功！正在扫描文件...");
        Dir dir = LittleFS.openDir("/");
        while (dir.next()) {
            Serial.print("发现文件: ");
            Serial.print(dir.fileName());
            Serial.print("  大小: ");
            Serial.println(dir.fileSize());
        }
    }

    // 2. 配置并启动热点 (AP模式)
    WiFi.mode(WIFI_AP); 
    if (WiFi.softAP(ap_ssid, ap_password,6)) 
    {
        Serial.println("WiFi 热点启动成功！");
        Serial.print("名称: "); Serial.println(ap_ssid);
        Serial.print("IP地址: "); Serial.println(WiFi.softAPIP());
    } else {
        Serial.println("WiFi 热点启动失败！");
    }

    // 3. 启动服务器
    server.on("/", handleRoot);
    server.serveStatic("/", LittleFS, "/"); 
    server.begin();
    Serial.println("HTTP 服务器已启动");
}

void loop() {
    server.handleClient();
}