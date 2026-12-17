#include <Arduino.h>
#include "config.h"
#include "connectivity.h"
#include <WiFi.h>
#include <PubSubClient.h>

namespace Connectivity
{
    WiFiClient wificlient;
    PubSubClient mqttClient(wificlient);

    void begin()
    {
        WiFi.mode(WIFI_STA);
        WiFi.begin(Config::WIFI_SSID, Config::WIFI_PASSWORD);

        unsigned long started = millis();

        while (WiFi.status() != WL_CONNECTED && millis() - started < 10000)
        {
            delay(500);
            Serial.print(".");
        }

        Serial.println();

        if (WiFi.status() == WL_CONNECTED)
        {
            Serial.print("WiFi is connected. IP: ");
            Serial.println(WiFi.localIP());
        }
        else
        {
            Serial.println("Wi-Fi connection failed");
        }

        mqttClient.setServer(Config::MQTT_HOST, Config::MQTT_PORT);
    }

    void loop()
    {
        static unsigned long lastWifiAttempt = 0;
        static unsigned long lastMqttAtempt = 0;
        unsigned long now = millis();

        if (WiFi.status() != WL_CONNECTED)
        {
            if (now - lastWifiAttempt >= 10000)
            {
                lastWifiAttempt = now;
                Serial.println("Reconnecting Wi-Fi...");
                WiFi.reconnect();
            }

            return;
        }

        if (!mqttClient.connected())
        {
            if (now - lastMqttAtempt >= 5000)
            {
                lastMqttAtempt = now;
                Serial.println("Connecting MQTT...");

                bool connected = mqttClient.connect(
                    Config::MQTT_CLIENT_ID,
                    Config::MQTT_USERNAME,
                    Config::MQTT_PASSWORD);

                if (connected)
                {
                    Serial.println("MQTT connected");
                    mqttClient.subscribe(Config::BUZZER_TOPIC);

                }
                else
                {
                    Serial.print("MQTT connection failed. State: ");
                    Serial.println(mqttClient.state());
                }
            }
            else
                return;
        }
        else
        {
            mqttClient.loop();
        }
    }

    bool publish(const char *topic, const char *payload, bool retained)
    {
        bool isPublished = mqttClient.publish(topic, payload, retained);
        return isPublished;
    }


    // Hàm cho phép main cung cấp một hàm nhận tin.
    void setMessageCallback(
        void (*callback)(char *, byte *, unsigned int)) // callback là con trỏ hàm trả void, nhận tên topic, dãy byte và độ dài.
    {
        // Giao con trỏ đó cho thư viện để dùng về sau.
        mqttClient.setCallback(callback); // Giao con trỏ đó cho thư viện để dùng về sau.
    }
}