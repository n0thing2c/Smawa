#pragma once

namespace Pump
{
    void begin();

    void update(float moisturePercent, bool lowWater);

    void stop();
}