#include "fan_controller.h"

FanController::FanController(ITempSensor& sensor, IFan& fan)
    : sensor_(sensor), fan_(fan) {
    fan_.set(false);  // REQ-05
}

bool FanController::isValid(const SensorReading& reading) {
    // REQ-06. A NaN value fails both comparisons, so it is invalid.
    return reading.ok && reading.temperatureC >= kMinValidC &&
           reading.temperatureC <= kMaxValidC;
}

void FanController::step() {
    const SensorReading reading = sensor_.read();

    if (!isValid(reading)) {
        state_ = State::Fault;  // REQ-07, REQ-08
        validCount_ = 0;
    } else {
        const float temp = reading.temperatureC;
        switch (state_) {
            case State::Off:
                if (temp >= kOnTempC) state_ = State::On;  // REQ-02
                break;
            case State::On:
                if (temp <= kOffTempC) state_ = State::Off;  // REQ-03
                break;
            case State::Fault:
                if (++validCount_ >= kRecoveryCount) {  // REQ-09
                    state_ = (temp <= kOffTempC) ? State::Off : State::On;
                }
                break;
        }
    }

    fan_.set(state_ != State::Off);  // REQ-04: otherwise unchanged
}
