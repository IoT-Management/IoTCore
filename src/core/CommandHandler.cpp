#include "CommandHandler.h"
#include "../IoTCore.h"
#include <WebServer.h>
#include <ArduinoJson.h>

WebServer server(80);
bool server_running = false;
IoTCore* iot_instance = nullptr;

// ==================== HTTP Handlers ====================

void handleCommand() {
    if (!iot_instance) {
        server.send(500, "text/plain", "Server not initialized");
        return;
    }

    if (!server.hasArg("plain")) {
        server.send(400, "text/plain", "No data provided");
        return;
    }

    String body = server.arg("plain");
    Serial.println("[Command] Received:");
    Serial.println(body);

    // Parse incoming JSON
    DynamicJsonDocument doc(256);
    DeserializationError error = deserializeJson(doc, body);

    if (error) {
        Serial.print("[Command] JSON parse error: ");
        Serial.println(error.c_str());
        server.send(400, "text/plain", "Invalid JSON");
        return;
    }

    // Get user's command callback
    auto callback = iot_instance->getCommandCallback();

    if (callback) {
        // Call user's command handler with parsed JSON
        callback(doc);
        server.send(200, "application/json", "{\"status\":\"ok\"}");
    } else {
        Serial.println("[Command] No callback registered");
        server.send(503, "text/plain", "No command handler");
    }
}

void handleRoot() {
    server.send(200, "text/plain", "IoTCore Active");
}

// ==================== Server Lifecycle ====================

void initCommandServer(IoTCore* instance) {
    if (!instance) {
        Serial.println("[Command] Invalid IoTCore instance");
        return;
    }
    iot_instance = instance;
    startCommandServer();
}

void startCommandServer() {
    if (server_running) {
        Serial.println("[Command] Server already running");
        return;
    }

    if (!iot_instance) {
        Serial.println("[Command] IoTCore instance not set");
        return;
    }

    server.on("/command", HTTP_POST, handleCommand);
    server.on("/", HTTP_GET, handleRoot);

    server.begin();
    server_running = true;

    Serial.println("[Command] Server started on port 80");
    Serial.println("[Command] POST /command - Send JSON commands");
}

void handleCommandClient() {
    if (!server_running) {
        return;  // Silent no-op if server not running
    }
    server.handleClient();
}