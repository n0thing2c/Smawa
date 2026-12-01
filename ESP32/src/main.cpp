#include <Arduino.h>
#include "temperature.h"
#include "config.h"
#include "connectivity.h"

void setup()
{
  Serial.begin(115200);
  Connectivity::begin();
  Temperature::begin();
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


}
