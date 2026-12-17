#include <Arduino.h>
#include "temperature.h"
#include "config.h"
#include "connectivity.h"
#include "water-level.h"
#include "light.h"
#include "buzzer.h"
#include "soil-moisture.h"
#include "pump.h"

// Hàm nhận bản tin MQTT. topic là tên kênh, payload trỏ tới dãy byte, length là số byte.
void onMqttMessage(char *topic, byte *payload, unsigned int length)
{
  if (String(topic) != Config::BUZZER_TOPIC)
  {
    return;
  }
  // Tạo chuỗi rỗng để ghép nội dung lệnh.
  String command;

  for (unsigned int i = 0; i < length; i++)
  {
    command += static_cast<char>(payload[i]);
  }
  // Bỏ khoảng trắng ở hai đầu lệnh, gồm cả dấu xuống dòng.
  command.trim();

  if (command == "BUZZER_ON")
  {
    // Bật còi và ghi lại mốc thời gian mới.
    Buzzer::start();
  }
}

void setup()
{
  Serial.begin(115200);
  Pump::begin();
  SoilMoisture::begin();
  Buzzer::begin();
  Connectivity::begin();
  Connectivity::setMessageCallback(onMqttMessage);
  Temperature::begin();
  WaterLevel::begin();
  Light::begin();
}

void loop()
{
  // Duy trì mạng, thử kết nối lại hoặc xử lý bản tin MQTT.
  Connectivity::loop();
  // Mỗi lượt đều xét thời gian tắt còi trước khi xét lịch đọc cảm biến.
  Buzzer::loop();

  static unsigned long lastPublish = 0;
  unsigned long now = millis();
  if (now - lastPublish < 5000)
  {
    return;
  }
  lastPublish = now;

  // -------- CB1 - Temperature --------------------

  float temperature = 0;
  bool isReadTemp = Temperature::readCelsius(temperature);
  if (isReadTemp)
  {
    String payload(temperature, 1);

    bool sent = Connectivity::publish(Config::TEMPERATURE_TOPIC, payload.c_str(), false);

    Serial.println(sent ? "Publish Temperature OK" : "Publish Temperature failed");
  }
  else
    Serial.println("Failed to read temperature");

  // ------ NC6 - Water Level and ntfy --------

  bool lowWater = WaterLevel::isWaterLow();
  Serial.println(lowWater ? "Water level LOW" : "Water level OK");

  const char *payload = (lowWater ? "LOW" : "OK");

  bool sent = Connectivity::publish(Config::WATER_LEVEL_TOPIC, payload, false);

  Serial.println(sent ? "Publish Water Level OK" : "Publish Water Level failed");

  // ---------- NC2 - Light --------
  float lightPercent = 0;
  bool isReadLight = Light::readPercent(lightPercent);
  if (isReadLight)
  {
    String payload(lightPercent, 1);

    bool sent = Connectivity::publish(Config::LIGHT_TOPIC, payload.c_str(), false);
    Serial.printf("Light: %.1f %%\n", lightPercent);

    Serial.println(sent ? "Publish Light OK" : "Publish Light failed");
  }
  else
  {
    Serial.println("Invalid light calibration");
  }

  // ---------- NC1 - Soil Moisture and Pump ----------
  float moisturePercent = 0;

  bool isReadMoisture = SoilMoisture::readPercent(moisturePercent);

  if(isReadMoisture)
  {
    Pump::update(moisturePercent, lowWater);
    String moisturePayload(moisturePercent, 1);

    bool sentMoisture = Connectivity::publish(Config::SOIL_MOISTURE_TOPIC, moisturePayload.c_str(), false);

    Serial.printf("Soil moisture: %.1f %%\n", moisturePercent);

    Serial.println(sentMoisture ? "Publish Soil Moisture OK" : "Publish Soil Moisture failed");

  }
  else
  {
    Pump::stop();

    Serial.println("Invalid soil calibration");
  }
}
