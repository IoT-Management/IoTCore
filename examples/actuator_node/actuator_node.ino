#include <IoTCore.h>

#define RELAY_PIN 13

IoTCore iot("actuator_node_1");

// Command callback - handles remote relay control
void handleRelayCommand(DynamicJsonDocument& doc) {
    Serial.println("[Relay] Command received:");
    serializeJsonPretty(doc, Serial);

    // Handle relay control
    if (doc.containsKey("action")) {
        String action = doc["action"];

        if (action == "on") {
            Serial.println("[Relay] Turning ON");
            digitalWrite(RELAY_PIN, HIGH);
        } else if (action == "off") {
            Serial.println("[Relay] Turning OFF");
            digitalWrite(RELAY_PIN, LOW);
        } else if (action == "toggle") {
            Serial.println("[Relay] Toggling");
            digitalWrite(RELAY_PIN, !digitalRead(RELAY_PIN));
        }
    }

    // Report current state
    int state = digitalRead(RELAY_PIN);
    Serial.print("[Relay] State: ");
    Serial.println(state);
}

void setup() {
    Serial.begin(115200);
    delay(100);

    // Configure WiFi
    iot.setWiFiCredentials("YourSSID", "YourPassword");

    // Configure device metadata
    iot.setDeviceMeta(
        "relay_actuator_001",       // node_uid
        "relay_actuator",           // node_type
        "main_room",                // location
        "relay_control_v1"          // plugin
    );

    // Enable command server for remote control
    iot.enableCommandServer(true);

    // Register relay command handler
    iot.onCommand(handleRelayCommand);

    // Initialize library
    iot.begin();

    // Setup GPIO for relay
    pinMode(RELAY_PIN, OUTPUT);
    digitalWrite(RELAY_PIN, LOW);  // Start OFF

    Serial.println("[Setup] Relay node ready!");
}

void loop() {
    // Monitor relay and report state
    int current_state = digitalRead(RELAY_PIN);

    // Report relay state
    iot.update({
        {"relay_state", (float)current_state}
    });

    delay(2000);  // Report every 2 seconds
}