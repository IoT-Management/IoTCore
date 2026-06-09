#pragma once

#include <Arduino.h>
#include <ArduinoJson.h>

// Send data with device metadata to gateway
void sendData(DynamicJsonDocument& doc, const String& server_url);