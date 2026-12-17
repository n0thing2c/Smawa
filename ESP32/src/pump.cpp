#include "pump.h"

#include <Arduino.h>

#include <config.h>

namespace Pump
{
    bool isRunning = false;

    void setRunning(bool running)
    {
        if (isRunning == running)
        {
            return;
        }
        // Nếu relay kích thấp thì bật bằng LOW. Với false đang dùng, bật bằng HIGH.
        const int onLevel = Config::PUMP_ACTIVE_LOW ? LOW : HIGH; 
        // Chọn mức tắt ngược với mức bật. Hiện tại tắt bằng LOW.
        const int offLevel = Config::PUMP_ACTIVE_LOW ? HIGH : LOW;

        digitalWrite(Config::PUMP_PIN, running ? onLevel : offLevel);

        isRunning = running;

        Serial.println(isRunning ? "Pump ON" : "Pump OFF");
    }

    void begin()
    {
        pinMode(Config::PUMP_PIN, OUTPUT);

        const int offLevel = Config::PUMP_ACTIVE_LOW ? HIGH : LOW;
        digitalWrite(Config::PUMP_PIN, offLevel);

        isRunning = false;
    }

    void update(float moisturePercent, bool lowWater)
    {
        if (lowWater)
        {
            stop();
            return;
        }

        if ( moisturePercent < Config::PUMP_ON_THRESHOLD)
        {
            setRunning(true);
        }
        else if ( moisturePercent >= Config::PUMP_OFF_THRESHOLD)
        {
            setRunning(false);
        }
    }

    void stop()
    {
        setRunning(false);
    }
}