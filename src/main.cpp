#include <Arduino.h>//接ard的api口
#include <ESP8266WiFi.h>//WIFI的第三方库
#include <ESP8266WebServer.h>//建立服务器，处理网页的请求

//8266的板子建立wifi，名称和密码
const char* ssid = "CYF_Test";
const char* password = "12345678";

ESP8266WebServer server(80); //http的端口80
const int led = LED_BUILTIN; //默认引脚


void handleRoot() 
{
  String html = "<h1>Control LED</h1>"; //1级标题
  html += "<a href='/on'><button>ON</button></a >";
  html += "<a href='/off'><button>OFF</button></a >";
  server.send(200, "text/html", html);//状态码200  
  //404
}


void setup() 
{
  //波特率看成语速
  Serial.begin(115200);//波特率为115200
  pinMode(led, OUTPUT); //将LED引脚设置为输出    
  
  WiFi.softAP(ssid, password); //wifi设置名称和密码
  Serial.println("WiFi Hotspot Started");
  Serial.print("IP Address: ");
  
  Serial.println(WiFi.softAPIP()); //192.168.4.1

  server.on("/", handleRoot); 

  server.on("/on", []() { digitalWrite(led, LOW); handleRoot(); });  
  server.on("/off", []() { digitalWrite(led, HIGH); handleRoot(); }); 
  
  server.begin(); 
}

void loop() {
  server.handleClient(); 
}