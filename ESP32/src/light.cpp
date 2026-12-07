#include "light.h"
#include <Arduino.h>
#include "config.h"

namespace Light
{
    void begin()
    {
        pinMode(Config::LIGHT_PIN, INPUT);
    }

    bool readPercent(float &percent)
    {
        const int raw = analogRead(Config::LIGHT_PIN);

        percent = raw / 4095.0f * 100.0f;

        return true;
    }
}