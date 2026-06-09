#include "OTAHandler.h"

#include <WiFi.h>
#include <HTTPClient.h>
#include <Update.h>
#include "../Config.h"

void notifyComplete(const String& node_id, const String& server_url);

void checkOTA(const String& node_id, const String& server_url) {
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("[OTA] WiFi not connected");
        return;
    }

    HTTPClient http;
    String url = server_url + "/ota/" + node_id;

    Serial.println("[OTA] Checking for updates...");

    if (!http.begin(url)) {
        Serial.println("[OTA] Failed to connect to OTA server");
        return;
    }

    int code = http.GET();

    // No update available (expected response)
    if (code == 204) {
        Serial.println("[OTA] No update available");
        http.end();
        return;
    }

    // Error response
    if (code != 200) {
        Serial.print("[OTA] Server error, code: ");
        Serial.println(code);
        http.end();
        return;
    }

    // Update available
    int contentLength = http.getSize();

    Serial.print("[OTA] Update available, size: ");
    Serial.print(contentLength);
    Serial.println(" bytes");

    // Validate content length
    if (contentLength <= 0) {
        Serial.println("[OTA] Invalid content length");
        http.end();
        return;
    }

    // Check available space
    if (contentLength > ESP.getFreeSketchSpace()) {
        Serial.println("[OTA] Not enough free space for update");
        Serial.print("[OTA] Free space: ");
        Serial.print(ESP.getFreeSketchSpace());
        Serial.print(", Required: ");
        Serial.println(contentLength);
        http.end();
        return;
    }

    Serial.println("[OTA] Starting firmware update...");

    // Begin OTA update
    if (!Update.begin(contentLength)) {
        Serial.println("[OTA] Update.begin() failed");
        Serial.print("[OTA] Error: ");
        Serial.println(Update.getError());
        http.end();
        return;
    }

    // Get stream and write data
    WiFiClient* stream = http.getStreamPtr();
    size_t written = Update.writeStream(*stream);

    Serial.print("[OTA] Bytes written: ");
    Serial.print(written);
    Serial.print("/");
    Serial.println(contentLength);

    if (written != contentLength) {
        Serial.println("[OTA] Write mismatch!");
        http.end();
        return;
    }

    // Finalize update
    if (!Update.end()) {
        Serial.println("[OTA] Update.end() failed");
        Serial.print("[OTA] Error: ");
        Serial.println(Update.getError());
        http.end();
        return;
    }

    http.end();

    Serial.println("[OTA] Update successful! Notifying server...");
    notifyComplete(node_id, server_url);

    Serial.println("[OTA] Restarting ESP32...");
    delay(1000);
    ESP.restart();
}

void notifyComplete(const String& node_id, const String& server_url) {
    HTTPClient http;
    String url = server_url + "/ota/complete/" + node_id;

    if (!http.begin(url)) {
        Serial.println("[OTA] Failed to notify completion");
        return;
    }

    int code = http.POST("");

    Serial.print("[OTA] Completion notification: ");
    Serial.println(code);

    http.end();
}