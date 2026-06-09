#pragma once

#include <Arduino.h>

// Forward declaration
class IoTCore;

// Initialize command server with reference to IoTCore instance
void initCommandServer(IoTCore* iot_instance);

// Start the command server (only call if enabled)
void startCommandServer();

// Handle incoming command requests (safe to call even if not started)
void handleCommandClient();