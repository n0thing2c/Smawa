#include "buzzer.h"

#include <Arduino.h>
#include "config.h"

namespace Buzzer
{
    bool isActive = false; // Cờ ghi nhớ còi có đang được yêu cầu kêu hay không.
    unsigned long startedAt = 0;

    void begin()
    {
        pinMode(Config::BUZZER_PIN, OUTPUT);
        digitalWrite(Config::BUZZER_PIN, LOW); // Xuất LOW để tắt còi lúc khởi động.

        isActive = false;  // Đánh dấu phần mềm đang ở trạng thái tắt.
    }

    void start()
    {
        digitalWrite(Config::BUZZER_PIN, HIGH);

        isActive = true;
        startedAt = millis();

        Serial.println("Buzzer ON");
    }

    void loop()
    {
        if (isActive && millis() - startedAt >= Config::BUZZER_DURATION_MS)
        {
            digitalWrite(Config::BUZZER_PIN, LOW);

            isActive = false;

            Serial.println("Buzzer OFF");
        }
    }
}