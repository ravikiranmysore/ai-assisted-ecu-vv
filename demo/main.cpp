#include <iostream>
#include "fan_controller.h"

struct FakeSensor : ITempSensor {
    SensorReading value{70.0F, true};
    SensorReading read() override { return value; }
};

struct FakeFan : IFan {
    bool on = false;
    void set(bool v) override { on = v; }
};

int main() {
    FakeSensor sensor;
    FakeFan fan;
    FanController controller(sensor, fan);

    for (float temp : {70.0F, 92.0F, 85.0F, 78.0F}) {
        sensor.value = {temp, true};
        controller.step();
        std::cout << temp << " C -> fan " << (fan.on ? "ON" : "OFF") << '\n';
    }
}
