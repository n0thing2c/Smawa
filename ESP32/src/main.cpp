#include <Arduino.h>
#include "temperature.h"
#include "config.h"
#include "connectivity.h"
#include "water-level.h"
#include "light.h"

void setup()
{
  Serial.begin(115200);
  Connectivity::begin();
  Temperature::begin();
  WaterLevel::begin();
  Light::begin();
}

void loop()
{
  Connectivity::loop();

  static unsigned long lastPublish = 0;
  unsigned long now = millis();
  if (now - lastPublish < 5000) {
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
  if(isReadLight)
  {
    String payload(lightPercent, 1);

    bool sent = Connectivity::publish(Config::LIGHT_TOPIC, payload.c_str(), false);
    Serial.printf("Light: %.1f %%\n", lightPercent);

    Serial.println(sent ? "Publish Light OK" : "Publish Light failed");
  }
  else{
    Serial.println("Invalid light calibration");
  }
  
}
