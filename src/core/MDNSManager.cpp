#include "MDNSManager.h"
#include <ESPmDNS.h>

void startMDNS(const String& node_id) {
    if (!MDNS.begin(node_id.c_str())) {
        Serial.println("[mDNS] Failed to start");
        return;
    }

    Serial.println("[mDNS] Started");
    Serial.print("[mDNS] Address: http://");
    Serial.print(node_id);
    Serial.println(".local");

    MDNS.addService("http", "tcp", 80);
}
