#include <Arduino.h>
#include "water-level.h"
#include "config.h"

namespace WaterLevel {
    void begin() {
        pinMode(Config::WATER_LEVEL_PIN, INPUT);
    }

    bool isWaterLow() {
        return analogRead(Config::WATER_LEVEL_PIN) < Config::WATER_LOW_THRESHOLD;
    }
}