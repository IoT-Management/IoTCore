#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "../Config.h"

void sendData(DynamicJsonDocument &doc, const String& server_url)
{
    if (WiFi.status() != WL_CONNECTED)
    {
        Serial.println("[Data] WiFi not connected, skipping send");
        return;
    }

    // Ensure node_id is present
    if (!doc.containsKey("node_id") || doc["node_id"].isNull()) {
        doc["node_id"] = String("unknown_node");
    }

    HTTPClient http;
    String url = server_url + "/data";

    if (!http.begin(url)) {
        Serial.println("[Data] Failed to begin HTTP");
        return;
    }

    http.addHeader("Content-Type", "application/json");

    String jsonString;
    serializeJson(doc, jsonString);

    Serial.println("[Data] Sending payload:");
    Serial.println(jsonString);

    int httpResponseCode = http.POST(jsonString);

    if (httpResponseCode > 0)
    {
        Serial.print("[Data] Response code: ");
        Serial.println(httpResponseCode);
    }
    else
    {
        Serial.print("[Data] Error: ");
        Serial.println(http.errorToString(httpResponseCode));
    }

    http.end();
}