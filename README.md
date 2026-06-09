# IoTCore

> A custom Arduino library for ESP32 — built specifically for The GateWay System project.
> Handles WiFi, OTA updates, data transmission, mDNS discovery, and command handling so you can focus on your device logic.

## What is IoTCore?

IoTCore is a purpose-built Arduino library that abstracts all the networking, OTA, and communication boilerplate for ESP32 nodes. It was created as part of a larger local-first IoT platform (The GateWay System) where ESP32 devices need to:
- Connect to WiFi
- Send sensor data to a local gateway as JSON
- Receive and handle remote commands
- Perform OTA (Over-The-Air) firmware updates
- Announce themselves via mDNS (`.local` addressing)

Instead of writing networking and OTA code from scratch on every device, you just use IoTCore.

## Features

- WiFi management with auto-reconnect
- Automatic JSON payload generation with device metadata
- OTA firmware update polling and installation
- mDNS support for `.local` device discovery
- Optional HTTP command server (POST `/command`)
- JSON command callback system
- Runtime configuration (no hardcoding needed)
- Feature flags via `Config.h` to enable/disable components

## Installation

1. Download or clone this repository
2. Copy the `IoTCore/` folder into your Arduino `libraries/` directory
3. Restart the Arduino IDE
4. Install the dependency: **ArduinoJson** (via Library Manager)

**Platform:** ESP32 only  
**Arduino IDE:** 1.8+ or 2.x  
**Dependency:** ArduinoJson

## Quick Start

```cpp
#include <IoTCore.h>

IoTCore iot("my_sensor_node");

void setup() {
  iot.setWiFiCredentials("YourSSID", "YourPassword");

  iot.setDeviceMeta(
    "sensor_uuid_001",      // Unique device UID
    "temperature_sensor",   // Device type
    "room_1",               // Location
    "dht22_plugin"          // Plugin name (used by gateway)
  );

  iot.enableCommandServer(true);     // Optional: enable remote command server
  iot.onCommand([](DynamicJsonDocument& doc) {
    String action = doc["action"];
    // handle action
  });

  iot.begin();
}

void loop() {
  iot.update({
    {"temperature", 23.5},
    {"humidity", 60.0}
  });
  delay(5000);
}
```

## API Reference

### Configuration Methods

| Method | Description |
|---|---|
| `IoTCore(id)` | Constructor — set device ID |
| `setWiFiCredentials(ssid, pass)` | Set WiFi credentials at runtime |
| `setDeviceMeta(uid, type, location, plugin)` | Set device metadata (included in every payload) |
| `setServerURL(url)` | Set gateway URL (default: from Config.h) |
| `enableCommandServer(bool)` | Enable/disable HTTP command server on port 80 |
| `onCommand(callback)` | Register callback for incoming JSON commands |

### Core Methods

| Method | Description |
|---|---|
| `begin()` | Initialize WiFi, mDNS, command server |
| `update({key, value, ...})` | Send sensor data, poll OTA, handle commands |

## JSON Payload Structure

Every `update()` call sends this to the gateway:

```json
{
  "node_id": "my_sensor_node",
  "node_uid": "sensor_uuid_001",
  "node_type": "temperature_sensor",
  "firmware_ver": "1.0",
  "location": "room_1",
  "plugin": "dht22_plugin",
  "data": {
  "temperature": 23.5,
  "humidity": 60.0
  }
}
```

## Config.h — Default Values

Edit `src/Config.h` to set compile-time defaults:

```cpp
#define WIFI_SSID       "YourSSID"
#define WIFI_PASS       "YourPassword"
#define SERVER_URL      "http://iot-gateway.local:9000"
#define ENABLE_OTA      true
#define ENABLE_DATA_SEND true
#define ENABLE_COMMAND_SERVER true
```

> Runtime values set via `setWiFiCredentials()` and `setServerURL()` always override Config.h defaults.

## OTA Updates

Nodes automatically poll the gateway for firmware updates on every `update()` call.

Flow:
1. Node polls `GET /ota/{node_id}` on the gateway
2. Gateway responds with binary firmware if an update is pending
3. Node flashes the firmware and reboots
4. Node notifies the gateway via `POST /ota/complete/{node_id}`

## Command Server

When `enableCommandServer(true)` is set, the node starts an HTTP server on port **80**.

Send commands to the node:

```bash
POST http://<device-ip>/command
Content-Type: application/json

{"action": "on"}
```

The registered `onCommand` callback receives the parsed `DynamicJsonDocument`.

## Examples

| Example | Description |
|---|---|
| `basic_node` | Temperature/humidity sensor with command handling |
| `actuator_node` | Relay control via remote commands |
| `advanced_config` | Full runtime configuration example |
| `minimal_example` | Bare minimum usage |

## Part of The GateWay System

IoTCore is the firmware-side library of a three-part IoT platform:

- **IoTCore** ← You are here (ESP32 library)
- **[The-GateWay-System]** — Local gateway (FastAPI, Python)
- **[The-Server-System]** — Cloud server (FastAPI + Dashboard)

## License

MIT