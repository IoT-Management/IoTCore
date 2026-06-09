/*
 * Advanced IoTCore Configuration Example
 * 
 * Demonstrates:
 * 1. Runtime WiFi configuration
 * 2. Device metadata setup  
 * 3. Command callback registration
 * 4. Complete setup flow
 */

#include <IoTCore.h>

// Create IoT device instance with device_id
IoTCore iot("sensor_node_01");

// Configuration flags
const bool ENABLE_COMMANDS = true;  // Set to false if you don't need remote commands
const String DEVICE_NODE_UID = "sensor_uuid_12345";
const String DEVICE_TYPE = "temperature_humidity_sensor";
const String DEVICE_LOCATION = "experimental_lab";
const String DEVICE_PLUGIN = "dht22_plugin";

// Command handler - processes incoming commands from gateway
void handleDeviceCommand(DynamicJsonDocument& doc) {
    Serial.println("\n[Commands] Incoming command:");
    serializeJsonPretty(doc, Serial);
    Serial.println();

    // Example: Handle status request
    if (doc.containsKey("cmd") && doc["cmd"] == "status") {
        Serial.println("[Commands] Status query - would respond with device info");
    }

    // Example: Handle parameter update
    if (doc.containsKey("set_param")) {
        String param = doc["set_param"];
        Serial.print("[Commands] Setting parameter: ");
        Serial.println(param);
    }

    // Your custom command logic goes here
}

void setup() {
    Serial.begin(115200);
    delay(1000);
    Serial.println("\n[Setup] IoTCore Advanced Configuration Example\n");

    // Step 1: Configure WiFi credentials (REQUIRED)
    Serial.println("[Setup] Step 1: Configuring WiFi...");
    iot.setWiFiCredentials("MySSID", "MyPassword123");
    Serial.println("[Setup] ✓ WiFi credentials set\n");

    // Step 2: Set device metadata (RECOMMENDED)
    Serial.println("[Setup] Step 2: Configuring device metadata...");
    iot.setDeviceMeta(
        DEVICE_NODE_UID,      // Unique identifier for this device
        DEVICE_TYPE,          // Type of device for categorization
        DEVICE_LOCATION,      // Physical location
        DEVICE_PLUGIN         // Plugin/firmware identifier
    );
    Serial.println("[Setup] ✓ Device metadata configured\n");

    // Step 3: Enable command server and register callback (OPTIONAL)
    Serial.println("[Setup] Step 3: Setting up command server...");
    if (ENABLE_COMMANDS) {
        iot.enableCommandServer(true);
        iot.onCommand(handleDeviceCommand);  // NEW: Register command callback
        Serial.println("[Setup] ✓ Command server ENABLED");
        Serial.println("[Setup] ✓ Command callback registered\n");
    } else {
        Serial.println("[Setup] ✓ Command server DISABLED (minimal resource usage)\n");
    }

    // Step 4: Initialize library
    Serial.println("[Setup] Step 4: Initializing IoTCore...");
    iot.begin();
    Serial.println("[Setup] ✓ IoTCore ready!\n");

    Serial.println("[Setup] Device is ready to receive and send data\n");
}

void loop() {
    // Simulate sensor readings
    float temperature = 20.0 + (random(0, 100) / 10.0);  // Simulate 20-30°C
    float humidity = 30.0 + (random(0, 700) / 10.0);     // Simulate 30-100%

    // Send data
    // Automatically wrapped with metadata:
    // {
    //   "node_id": "sensor_node_01",
    //   "node_uid": "sensor_uuid_12345",
    //   "node_type": "temperature_humidity_sensor",
    //   "firmware_ver": "1.0",
    //   "location": "experimental_lab",
    //   "plugin": "dht22_plugin",
    //   "data": {
    //     "temperature": 25.5,
    //     "humidity": 65.0
    //   }
    // }

    iot.update({
        {"temperature", temperature},
        {"humidity", humidity}
    });

    delay(5000);  // Send every 5 seconds
}
