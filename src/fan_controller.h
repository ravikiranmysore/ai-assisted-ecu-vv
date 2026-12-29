#pragma once

#include "interfaces.h"

enum class State { Off, On, Fault };

class FanController {
public:
    static constexpr float kOnTempC = 90.0F;
    static constexpr float kOffTempC = 80.0F;
    static constexpr float kMinValidC = -40.0F;
    static constexpr float kMaxValidC = 150.0F;
    static constexpr int kRecoveryCount = 5;

    FanController(ITempSensor& sensor, IFan& fan);

    // Call once every 100 ms (REQ-01).
    void step();

    State state() const { return state_; }
    bool hasFault() const { return state_ == State::Fault; }

private:
    static bool isValid(const SensorReading& reading);

    ITempSensor& sensor_;
    IFan& fan_;
    State state_ = State::Off;
    int validCount_ = 0;
};
