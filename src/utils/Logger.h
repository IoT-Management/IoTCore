#pragma once

#include <Arduino.h>

class Logger {
public:
    static void log(const String& message);
};