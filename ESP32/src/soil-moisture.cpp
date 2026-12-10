#include "soil-moisture.h"
#include <Arduino.h>
#include "config.h"

namespace SoilMoisture
{
    void begin()
    {
        pinMode(Config::SOIL_MOISTURE_PIN, INPUT);
    }

    bool readPercent(float &percent)
    {
        if (Config::SOIL_DRY_RAW == Config::SOIL_WET_RAW)
        {
            return false;
        }

        const int raw = analogRead(Config::SOIL_MOISTURE_PIN);

        long moisture = map(raw, Config::SOIL_DRY_RAW,Config::SOIL_WET_RAW, 0, 100);

        percent = constrain(moisture, 0L, 100L);
        return true;
    }
}