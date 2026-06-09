#include "WiFiManager.h"
#include <WiFi.h>

unsigned long lastReconnectAttempt = 0;
const unsigned long reconnectInterval = 5000; // 5 sec

void connectWiFi(const String& ssid, const String& password) {
    Serial.println("[WiFi] Connecting...");
    Serial.print("[WiFi] SSID: ");
    Serial.println(ssid);

    WiFi.begin(ssid.c_str(), password.c_str());

    int retry = 0;

    while (WiFi.status() != WL_CONNECTED && retry < 20) {
        delay(500);
        Serial.print(".");
        retry++;
    }

    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\n[WiFi] Connected!");
        Serial.print("[WiFi] IP: ");
        Serial.println(WiFi.localIP());
    } else {
        Serial.println("\n[WiFi] Failed to connect");
    }
}

void maintainWiFi(const String& ssid, const String& password) {
    if (WiFi.status() == WL_CONNECTED) return;

    unsigned long now = millis();

    if (now - lastReconnectAttempt > reconnectInterval) {
        Serial.println("[WiFi] Reconnecting...");
        WiFi.disconnect();
        WiFi.begin(ssid.c_str(), password.c_str());
        lastReconnectAttempt = now;
    }
}