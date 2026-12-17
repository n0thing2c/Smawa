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
const char SOIL_MOISTURE_TOPIC[] = "soil_moisture";
const char LIGHT_TOPIC[] = "light";
const char BUZZER_TOPIC[] = "buzzer";

const int DHT_PIN = 15;
const int WATER_LEVEL_PIN = 34;
const int LIGHT_PIN = 35;
const int BUZZER_PIN = 25;
const int SOIL_MOISTURE_PIN = 32;
const int PUMP_PIN = 26;

const int SOIL_DRY_RAW = 3000;
const int SOIL_WET_RAW = 1500;

const float PUMP_ON_THRESHOLD = 40.0f;
const float PUMP_OFF_THRESHOLD = 45.0f;

const bool PUMP_ACTIVE_LOW = false; // Relay turns on with HIGH.


const unsigned long BUZZER_DURATION_MS = 10000;}
