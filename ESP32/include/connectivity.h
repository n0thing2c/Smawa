#pragma once

#include "Arduino.h"

namespace Connectivity
{
    void begin(); // Initialize Wi-Fi and MQTT
    void loop();  // Maintain Wi-Fi and MQTT connections.

    // Publish a message to an MQTT topic.
    bool publish(const char *topic, const char *payload, bool retained = false);
    void setMessageCallback(void (*callback)(char *, byte *, unsigned int));
}
