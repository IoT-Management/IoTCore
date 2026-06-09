#include "Logger.h"

void Logger::log(const String& message) {
    Serial.println("[LOG] " + message);
}