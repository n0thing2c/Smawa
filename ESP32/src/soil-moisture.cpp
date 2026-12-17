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
        
         // Đổi tuyến tính 3000 thành 0 và 1500 thành 100. map tính bằng số nguyên, bỏ phần lẻ.
        const int raw = analogRead(Config::SOIL_MOISTURE_PIN);

        long moisture = map(raw, Config::SOIL_DRY_RAW,Config::SOIL_WET_RAW, 0, 100);
        // Chặn kết quả trong 0–100. Hậu tố L chỉ hằng số long, kết quả được gán vào biến float.
        percent = constrain(moisture, 0L, 100L);
        return true;
    }
}