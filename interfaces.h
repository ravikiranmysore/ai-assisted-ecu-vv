#pragma once

struct SensorReading {
    float temperatureC;
    bool ok;
};

// REQ-10: the controller only sees these interfaces.
class ITempSensor {
public:
    virtual ~ITempSensor() = default;
    virtual SensorReading read() = 0;
};

class IFan {
public:
    virtual ~IFan() = default;
    virtual void set(bool on) = 0;
};
