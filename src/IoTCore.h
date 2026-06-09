#pragma once

#include <Arduino.h>
#include <ArduinoJson.h>
#include <functional>

class IoTCore {
public:
    // Command callback type - receives parsed JSON document from command
    typedef std::function<void(DynamicJsonDocument&)> CommandCallback;

private:
    // Core
    String device_id;

    // WiFi Configuration
    String wifi_ssid;
    String wifi_password;

    // Device Metadata
    String node_uid;
    String node_type;
    String location;
    String plugin;
    String firmware_ver;

    // Server Configuration
    String server_url;

    // Feature Flags
    bool command_server_enabled;

    // Command Callback
    CommandCallback command_callback;

public:
    IoTCore(const String& id);

    // ==================== Configuration Methods ====================
    
    // Set WiFi credentials for connection
    void setWiFiCredentials(const String& ssid, const String& password);

    // Set device metadata (will be included in all JSON payloads)
    void setDeviceMeta(
        const String& uid,
        const String& type,
        const String& loc,
        const String& plg
    );

    // Enable/disable command server (webserver for receiving commands)
    void enableCommandServer(bool enable);

    // Set server URL for data transmission and OTA
    void setServerURL(const String& url);

    // Register callback function for incoming commands
    // Callback receives parsed JSON document with command data
    void onCommand(CommandCallback callback);

    // ==================== Core Methods ====================
    
    // Initialize library (connects WiFi, starts services)
    void begin();

    // Send sensor data to gateway with automatic metadata injection
    void update(std::initializer_list<std::pair<const char*, float>> data);

    // ==================== Internal Getters ====================
    
    String getWiFiSSID() const;
    String getWiFiPassword() const;
    String getNodeUID() const;
    String getNodeType() const;
    String getLocation() const;
    String getPlugin() const;
    String getFirmwareVer() const;
    String getServerURL() const;
    bool isCommandServerEnabled() const;

    // Get command callback (used by CommandHandler)
    CommandCallback getCommandCallback() const;
};