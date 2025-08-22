#include <WiFi.h>

// 你的网络 SSID 和密码
const char* ssid     = "M5Stack-Production";
const char* password = "m5stack1234";

// 存储最强 AP 的信息
uint8_t bestBSSID[6];
int bestChannel  = 0;
int32_t bestRSSI = INT32_MIN;

void printMac(const uint8_t* mac)
{
    for (int i = 0; i < 6; i++) {
        Serial.printf("%02X", mac[i]);
        if (i < 5) Serial.print(":");
    }
}

void setup()
{
    delay(3000);  // 等待串口初始化
    Serial.begin(115200);
    delay(100);

    Serial.printf("Scanning for SSID \"%s\"...\r\n", ssid);
    // 同步扫描，包括隐藏网络
    int n = WiFi.scanNetworks(/*async=*/false, /*hidden=*/true);
    if (n <= 0) {
        Serial.println("No networks found");
        return;
    }

    // 遍历扫描结果, 查找指定 SSID 的 AP
    for (int i = 0; i < n; i++) {
        if (WiFi.SSID(i) == ssid) {
            int32_t rssi   = WiFi.RSSI(i);
            int ch         = WiFi.channel(i);
            uint8_t* bssid = WiFi.BSSID(i);

            Serial.printf("  [%02d] RSSI=%4d dBm, CH=%2d, BSSID=", i, rssi, ch);
            printMac(bssid);
            Serial.println();

            // 选取 RSSI 最大的那台
            if (rssi > bestRSSI) {
                bestRSSI    = rssi;
                bestChannel = ch;
                memcpy(bestBSSID, bssid, 6);
            }
        }
    }

    if (bestChannel == 0) {
        Serial.println("❌ 没有找到匹配的 AP");
        return;
    }

    Serial.printf("Best AP → RSSI=%d dBm, CH=%d, BSSID=", bestRSSI, bestChannel);
    printMac(bestBSSID);
    Serial.println("\r\nConnecting...");

    // 指定信道和 BSSID 强制连接
    WiFi.begin(ssid, password, bestChannel, bestBSSID);

    unsigned long start = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - start < 20000) {
        Serial.print('.');
        delay(500);
    }
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\r\n✅ Connected");
        Serial.print("IP address: ");
        Serial.println(WiFi.localIP());
    } else {
        Serial.println("\r\n❌ Connection failed or timeout");
    }
}

void loop()
{
    // 用户主循环...
}
