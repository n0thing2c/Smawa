#include "temperature.h"

#include <DHT.h>
#include <cmath>
#include "config.h"

using namespace std;

namespace Temperature {
    DHT dht(Config::DHT_PIN, DHT11);

    void begin() {
        dht.begin();
    }

    bool readCelsius(float &celsius) {
        float value = dht.readTemperature();

        if(!isnan(value)) {
            celsius = value;
            return true;
        }
        else return false;
    }
}