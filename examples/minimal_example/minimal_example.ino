/*
 * Minimal IoTCore Example
 * 
 * Quickstart guide - minimum code needed to send data to gateway
 */

#include <IoTCore.h>

IoTCore iot("my_sensor");

// Simple command handler
void handleCommand(DynamicJsonDocument& doc) {
    Serial.println("[App] Command received:");
    serializeJson(doc, Serial);
    Serial.println();
}

void setup() {
    // Set WiFi credentials
    iot.setWiFiCredentials("YourWiFiSSID", "YourPassword");
    
    // Set device metadata
    iot.setDeviceMeta("sensor_uid", "sensor", "room1", "light_v1");
    
    // Optional: Enable command server and register handler
    iot.enableCommandServer(true);
    iot.onCommand(handleCommand);
    
    // Start the library
    iot.begin();
}

void loop() {
    // Send data - metadata is automatically added
    iot.update({
        {"light_level", 500.0},
        {"motion", 1.0}
    });
    
    delay(5000);
}
