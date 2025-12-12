#include <Arduino.h>
#include <WiFi.h>           // ESP32 版 WiFi 库
#include <WebServer.h>      // ESP32 版 WebServer 库
#include <DNSServer.h>      // ESP32 同样支持该库
#include <esp_wifi.h>       // 底层 MAC 读取
#include <esp_system.h>
#include <esp_mac.h>
#include "shockModule.h"    // 电击功能头文件
#include "Adafruit_NeoPixel.h"
#include "Arduino_BMI270_BMM150.h"
#include "main.h"
#include "generateHTML.h"


// ------------------ 宏定义及全局变量 ------------------
#define MAX_CONNECTIONS_NUM 3 // 遥控热点最大连接数

// const int ledPin = 2; // 如果你的板载 LED 在 GPIO2，那就保留；否则请改为实际 IO 口
const int batDetPin = 0;
const int swPin = 3;
const int pwCtlPin = 1;

// 网页控制缓存参数
int slider_temp[5] = {0, 0, 0, 1, 0};
uint8_t switch_temp = 0;
String selectedMode_temp = "2"; // 默认模式：SHOCK_MODE_AC_BIDIR

char wifiName[32];
const char* ssid = "SHOCK⚡32c3 ";  // 可以自行改成 "SHOCK⚡32 " 等
const char* password = "";

const byte DNS_PORT = 53;                // DNS 端口号
IPAddress apIP(192, 168, 4, 1);          // ESP32 AP 模式的 IP

WebServer webServer(80);   // ESP32 版 WebServer
DNSServer dnsServer;

// 声明一个电刺激结构体
shockPluse_t shockPluse_s = {
    .GPIO_Pin_Boost_L = 7,
    .GPIO_Pin_Net_P   = 10,
    .GPIO_Pin_Net_N   = 6,
    .LEDC_CHANNEL     = 0,
    .LEDC_RESOLUTION  = 8,
    .output_mode      = SHOCK_MODE_AC_BIDIR,
};

// Matrix Data PIN
#define PIN_PIXS 2
#define PIX_NUM 1

Adafruit_NeoPixel pixels(PIX_NUM, PIN_PIXS, NEO_GRB + NEO_KHZ800);


#ifndef I2CSPEED
#define I2CSPEED 100000
#endif

BoschSensorClass *myIMU;

void inline initBoard() {
  pixels.begin();
  pixels.setBrightness(10);
  pixels.clear();
}

void inline pixelsCheck() {
  pixels.fill(0xFF0000, 0, PIX_NUM);
  pixels.show();
  sleep(1);
  pixels.fill(0xFF00, 0, PIX_NUM);
  pixels.show();
  sleep(1);
  pixels.fill(0xFF, 0, PIX_NUM);
  pixels.show();
  sleep(1);
  pixels.fill(0xFFFFFF, 0, PIX_NUM);
  pixels.show();
  sleep(1);
  pixels.clear();
}

// ------------------ Setup 函数 ------------------
void setup() {
  Serial.begin(115200);
  // pinMode(ledPin, OUTPUT); 
  // digitalWrite(ledPin, HIGH); // 先关闭 LED

  pinMode(batDetPin, INPUT); // GPIO0 电量检测 输入模式
  pinMode(swPin, INPUT_PULLUP); // GPIO3 复用按钮 输入模式
  pinMode(pwCtlPin, OUTPUT); // GPIO1 电源自锁 输出模式
  digitalWrite(pwCtlPin,  HIGH);

  while (digitalRead(swPin) == LOW)
  {
    if (digitalRead(swPin) == LOW)
    {
      delay(1000);
      if (digitalRead(swPin) == LOW)
      {
        digitalWrite(pwCtlPin,  HIGH); // 电源自锁
        Serial.println("SHOCKER BEGIAN");
        break;
      }
      else digitalWrite(pwCtlPin,  LOW); // 电源自锁
    }
    else digitalWrite(pwCtlPin,  LOW); // 电源自锁
  }

  // 获取 MAC 地址并拼接到 AP 名称后（底层 API）
  uint8_t mac[6] = {0};
  esp_read_mac(mac, ESP_MAC_WIFI_STA);
  char macStr[18];
  sprintf(macStr, "%02X:%02X:%02X:%02X:%02X:%02X",
          mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
  Serial.print("MAC Address: ");
  Serial.println(macStr);
  sprintf(wifiName, "%s%s", ssid, macStr);

  // 配置 WebServer 路由
  webServer.on("/", HTTP_GET, []() {
    webServer.send(200, "text/html", generateHTML());
  });

  webServer.on("/slider", HTTP_POST, []() {
    String sliderId = webServer.arg("slider");
    String value = webServer.arg("value");
    Serial.println("滑条 " + sliderId + " 的值: " + value);
    slider_temp[sliderId.toInt()-1] = value.toInt();
    shockPluseSenseSet(&shockPluse_s, 
      slider_temp);
    webServer.send(200, "text/plain", "OK");
  });

  webServer.on("/switch", HTTP_POST, []() {
    String state = webServer.arg("state");
    Serial.println("开关状态: " + String(state == "true" ? "ON" : "OFF"));
    switch_temp = state == "true" ? 1 : 0;
    if (switch_temp == 0) {
      shockPluseStop(&shockPluse_s); // 关闭时释放残余电压
    }
    webServer.send(200, "text/plain", "OK");
  });

  webServer.on("/mode", HTTP_POST, []() {
    String mode = webServer.arg("mode");
    selectedMode_temp = mode;
    int modeInt = mode.toInt();
    if (modeInt < 0) modeInt = 0;
    if (modeInt > 3) modeInt = 3;
    shockPluse_s.output_mode = static_cast<shock_output_mode_t>(modeInt);
    Serial.println("模式选择: " + selectedMode_temp);
    webServer.send(200, "text/plain", "OK");
  });


  // 初始化电刺激功能
  shockAllInit(&shockPluse_s);
  // 确保初始输出模式与前端默认选项一致
  shockPluse_s.output_mode = SHOCK_MODE_AC_BIDIR;

  initBoard();
  pixelsCheck();

  // 初始化 IMU
  Wire.begin(4, 5, I2CSPEED);
  myIMU = new BoschSensorClass(Wire);
  if (!myIMU->begin()) {
    Serial.println("Failed to initialize IMU!");
    while (1);
  }

  Serial.print("Accelerometer sample rate = ");
  Serial.print(myIMU->accelerationSampleRate());
  Serial.println(" Hz");
  Serial.println();
  Serial.println("Acceleration in G's");
  Serial.println("X\tY\tZ");

  Serial.print("Gyroscope sample rate = ");
  Serial.print(myIMU->gyroscopeSampleRate());
  Serial.println(" Hz");
  Serial.println();
  Serial.println("Gyroscope in degrees/second");
  Serial.println("X\tY\tZ");
}

// ------------------ Loop 函数 ------------------
void loop() {
  static bool isAPMode = false; // 用于跟踪当前是否处于 AP 模式

  // 如果 AP 下有人连接，且当前非 AP 广播模式(isAPMode=false 说明之前已停播)，则只处理 web
  // 如果 AP 下无人连接，且当前是 AP 模式(isAPMode=true)，则启动/恢复广播
  // 以下逻辑可按自身需求进行修改

  // 检测到有设备连接到热点
  if (WiFi.softAPgetStationNum() > 0 && isAPMode) {
    // 启动 Web 和 DNS 服务
    dnsServer.start(DNS_PORT, "*", apIP);
    webServer.begin();
    isAPMode = false;
    Serial.println("HTTP and DNS services started, AP broadcast stopped.");
  }
  // 检测到没有设备连接到热点
  else if (WiFi.softAPgetStationNum() == 0 && !isAPMode) {
    // digitalWrite(ledPin, HIGH); // 关闭 LED

    // 重新初始化 AP
    WiFi.mode(WIFI_AP);
    WiFi.softAPConfig(apIP, apIP, IPAddress(255, 255, 255, 0));

    // channel=0 表示自动选择，隐藏(SSID hidden)=0(不隐藏)，最大连接数=MAX_CONNECTIONS_NUM
    if(WiFi.softAP(wifiName, password, 0, 0, MAX_CONNECTIONS_NUM)) {
      Serial.println("ESP32 SoftAP is right");
    }

    // 停止 Web 和 DNS 服务
    dnsServer.stop();
    webServer.close();

    isAPMode = true;
    Serial.println("AP broadcast started, HTTP and DNS services stopped.");
  }

  // 如果不是 AP 模式，则处理 WebServer 和 DNSServer 请求
  if (!isAPMode) {
    // 如果开关被打开，则让 LED 闪烁/或者其他动作
    if (switch_temp == 1) {
      pixels.setPixelColor(0, pixels.Color(128, 0, 128)); // 设置第一个灯为紫色
      pixels.show();
    } 
    else {
      pixels.setPixelColor(0, pixels.Color(0, 128, 128)); // 设置第一个灯为紫色
      pixels.show();
    }

    // 处理 web 请求
    webServer.handleClient();
    // dnsServer.processNextRequest(); // 若你需要 DNS 劫持，可以开启
  }
  else {
    pixels.setPixelColor(0, pixels.Color(60, 60, 60)); // 设置第一个灯为灰色
    pixels.show();
  }

  // switch_temp == 1 才执行 shockPulseSenseUnit
  if (switch_temp == 1) {
    shockPulseSenseUnit(&shockPluse_s);
  }

  float x, y, z;
  if (myIMU->accelerationAvailable()) {
    myIMU->readAcceleration(x, y, z);
    // Serial.printf(">accelX: %f\n>accelY: %f\n>accelz: %f\n", x, y, z);
  }
  if (myIMU->gyroscopeAvailable()) {
    myIMU->readGyroscope(x, y, z);
    // Serial.printf(">gyroX: %f\n>gyroY: %f\n>gyroZ: %f\n", x, y, z);
  }

  int adcVal = analogRead(0); // 读 ADC1_CH0
  Serial.print("ADC value on GPIO0 = ");
  Serial.println(adcVal);
  delay(1);

  if (digitalRead(swPin) == LOW)
  {
    pixels.fill(pixels.Color(128, 128, 0)); // 设置所有灯为黄色
    pixels.show();
    delay(2000);
    if (digitalRead(swPin) == LOW)
    {
      Serial.println("SHOCKER STOP");
      pixels.clear();
      pixels.show();
      digitalWrite(pwCtlPin,  LOW); // 电源解锁
      while (1)
      {
      }
      
    }
  }

}
