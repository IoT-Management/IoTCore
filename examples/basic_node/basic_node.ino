#include <IoTCore.h>

IoTCore iot("sensor_node_1");

// Command callback - handles remote commands
void handleCommand(DynamicJsonDocument& doc) {
    Serial.println("[App] Processing command:");
    serializeJsonPretty(doc, Serial);
    Serial.println();

    // Example: Handle different actions
    if (doc.containsKey("action")) {
        String action = doc["action"];

        if (action == "status") {
            Serial.println("[App] Status requested");
            // Send device status
        } else if (action == "reboot") {
            Serial.println("[App] Reboot command received");
            // Schedule reboot
        }
    }
}

void setup() {
    // Configure WiFi runtime
    iot.setWiFiCredentials("YourSSID", "YourPassword");

    // Configure device metadata (will be included in ALL payloads)
    iot.setDeviceMeta(
        "sensor_uuid_001",          // Unique device identifier
        "temperature_sensor",        // Device type
        "room_1",                    // Location
        "dht22_plugin"               // Plugin/firmware identifier
    );

    // Enable command server to receive remote commands
    iot.enableCommandServer(true);

    // Register callback for incoming commands
    iot.onCommand(handleCommand);

    // Initialize library
    iot.begin();

    Serial.println("\n[App] Setup complete!");
}

void loop() {
    // Read sensors and send data
    float temp = 22.5 + (random(-20, 20) / 10.0);  // Simulate 20-25°C
    float humidity = 55.0 + (random(-30, 30) / 10.0);  // Simulate 40-70%

    Serial.print("[App] Sending: temp=");
    Serial.print(temp);
    Serial.print(", humidity=");
    Serial.println(humidity);

    iot.update({
        {"temperature", temp},
        {"humidity", humidity}
    });

    delay(5000);  // Send every 5 seconds
}