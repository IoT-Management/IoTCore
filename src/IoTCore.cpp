#include "IoTCore.h"

#include "core/WiFiManager.h"
#include "core/DataSender.h"
#include "core/OTAHandler.h"
#include "core/CommandHandler.h"
#include "core/MDNSManager.h"
#include "Config.h"

IoTCore::IoTCore(const String& id) {
    device_id = id;

    // Initialize defaults
    wifi_ssid = "";
    wifi_password = "";
    node_uid = "unknown";
    node_type = "sensor";
    location = "unknown";
    plugin = "default";
    firmware_ver = "1.0";
    server_url = SERVER_URL;
    command_server_enabled = false;
    command_callback = nullptr;
}

// ==================== WiFi Configuration ====================
void IoTCore::setWiFiCredentials(const String& ssid, const String& password) {
    wifi_ssid = ssid;
    wifi_password = password;
    Serial.print("[IoTCore] WiFi credentials set: ");
    Serial.println(ssid);
}

// ==================== Device Metadata ====================
void IoTCore::setDeviceMeta(
    const String& uid,
    const String& type,
    const String& loc,
    const String& plg
) {
    node_uid = uid;
    node_type = type;
    location = loc;
    plugin = plg;
    Serial.println("[IoTCore] Device metadata configured");
}

// ==================== Command Server Control ====================
void IoTCore::enableCommandServer(bool enable) {
    command_server_enabled = enable;
    Serial.print("[IoTCore] Command server: ");
    Serial.println(enable ? "ENABLED" : "DISABLED");
}

// ==================== Server URL Configuration ====================
void IoTCore::setServerURL(const String& url) {
    server_url = url;
    Serial.print("[IoTCore] Server URL set: ");
    Serial.println(url);
}

// ==================== Command Callback Registration ====================
void IoTCore::onCommand(CommandCallback callback) {
    command_callback = callback;
    Serial.println("[IoTCore] Command callback registered");
}

// ==================== Core Functions ====================
void IoTCore::begin() {
    Serial.begin(115200);
    delay(100);
    Serial.println("\n[IoTCore] Starting...");

    // Fallback: use Config.h defaults if not set
    if (wifi_ssid.isEmpty()) {
        wifi_ssid = WIFI_SSID;
        wifi_password = WIFI_PASS;
        Serial.println("[IoTCore] Using default WiFi credentials from Config.h");
    }

    connectWiFi(wifi_ssid, wifi_password);
    startMDNS(device_id);

    // Only start command server if explicitly enabled
    if (command_server_enabled) {
        initCommandServer(this);  // Pass IoTCore instance to handler
    }

    Serial.println("[IoTCore] Initialization complete");
}

void IoTCore::update(std::initializer_list<std::pair<const char*, float>> data) {
    maintainWiFi(wifi_ssid, wifi_password);

    // Build complete JSON with metadata
    DynamicJsonDocument doc(512);

    // Add core fields
    doc["node_id"] = device_id;
    doc["node_uid"] = node_uid;
    doc["node_type"] = node_type;
    doc["firmware_ver"] = firmware_ver;
    doc["location"] = location;
    doc["plugin"] = plugin;

    // Add user data
    JsonObject data_obj = doc.createNestedObject("data");
    for (auto &item : data) {
        data_obj[item.first] = item.second;
    }

    #if ENABLE_DATA_SEND
        sendData(doc, server_url);
    #endif

    #if ENABLE_OTA
        checkOTA(device_id, server_url);
    #endif

    // Only handle command server if enabled
    if (command_server_enabled) {
        handleCommandClient();
    }
}

// ==================== Getters ====================
String IoTCore::getWiFiSSID() const { return wifi_ssid; }
String IoTCore::getWiFiPassword() const { return wifi_password; }
String IoTCore::getNodeUID() const { return node_uid; }
String IoTCore::getNodeType() const { return node_type; }
String IoTCore::getLocation() const { return location; }
String IoTCore::getPlugin() const { return plugin; }
String IoTCore::getFirmwareVer() const { return firmware_ver; }
String IoTCore::getServerURL() const { return server_url; }
bool IoTCore::isCommandServerEnabled() const { return command_server_enabled; }

// Get command callback for use by CommandHandler
IoTCore::CommandCallback IoTCore::getCommandCallback() const {
    return command_callback;
}