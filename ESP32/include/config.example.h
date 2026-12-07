#pragma once


namespace Config {
const char WIFI_SSID[] = "";
const char WIFI_PASSWORD[] = "";
const char MQTT_HOST[] = "";
const unsigned short MQTT_PORT = 1883;
const char MQTT_USERNAME[] = "";
const char MQTT_PASSWORD[] = "";
const char MQTT_CLIENT_ID[] = "smawa-esp32-thinh";
const int WATER_LOW_THRESHOLD = 700;


const char TEMPERATURE_TOPIC[] = "temperature";
const char WATER_LEVEL_TOPIC[] = "water_level";
const char SOIL_MOISTURE_TOPIC[] = "soil_moilsture";
const char LIGHT_TOPIC[] = "light";

const int DHT_PIN = 15;
const int WATER_LEVEL_PIN = 34;
const int LIGHT_PIN = 35;
}
