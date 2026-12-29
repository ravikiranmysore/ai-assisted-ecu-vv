#include <gtest/gtest.h>

#include <limits>

#include "fan_controller.h"

namespace {

struct FakeSensor : ITempSensor {
    SensorReading value{70.0F, true};
    SensorReading read() override { return value; }
};

struct FakeFan : IFan {
    bool on = true;  // starts true so the startup test means something
    void set(bool v) override { on = v; }
};

class FanControllerTest : public ::testing::Test {
protected:
    FakeSensor sensor;
    FakeFan fan;
    FanController controller{sensor, fan};

    void step(float temp, bool ok = true) {
        sensor.value = {temp, ok};
        controller.step();
    }
};

TEST_F(FanControllerTest, REQ05_FanOffAtStartup) {
    EXPECT_FALSE(fan.on);
}

TEST_F(FanControllerTest, REQ02_TurnsOnAt90) {
    step(89.9F);
    EXPECT_FALSE(fan.on);
    step(90.0F);
    EXPECT_TRUE(fan.on);
}

TEST_F(FanControllerTest, REQ03_TurnsOffAt80) {
    step(95.0F);
    step(80.1F);
    EXPECT_TRUE(fan.on);
    step(80.0F);
    EXPECT_FALSE(fan.on);
}

TEST_F(FanControllerTest, REQ04_KeepsStateBetweenLimits) {
    step(85.0F);
    EXPECT_FALSE(fan.on);
    step(95.0F);
    step(85.0F);
    EXPECT_TRUE(fan.on);
}

TEST_F(FanControllerTest, REQ06_RangeLimitsAreValid) {
    step(-40.0F);
    EXPECT_FALSE(controller.hasFault());
    step(150.0F);
    EXPECT_FALSE(controller.hasFault());
}

TEST_F(FanControllerTest, REQ06_InvalidReadingsAreDetected) {
    const float nan = std::numeric_limits<float>::quiet_NaN();
    for (float temp : {-40.1F, 150.1F, nan}) {
        FanController fresh{sensor, fan};
        sensor.value = {temp, true};
        fresh.step();
        EXPECT_TRUE(fresh.hasFault()) << temp;
    }
}

TEST_F(FanControllerTest, REQ07_REQ08_SensorErrorTurnsFanOnAndSetsFault) {
    step(70.0F, false);
    EXPECT_TRUE(fan.on);
    EXPECT_TRUE(controller.hasFault());
}

TEST_F(FanControllerTest, REQ09_ClearsFaultAfterFiveValidReadings) {
    step(70.0F, false);
    for (int i = 0; i < 4; ++i) step(70.0F);
    EXPECT_TRUE(controller.hasFault());
    EXPECT_TRUE(fan.on);
    step(70.0F);
    EXPECT_FALSE(controller.hasFault());
    EXPECT_FALSE(fan.on);
}

TEST_F(FanControllerTest, REQ09_InvalidReadingRestartsCount) {
    step(70.0F, false);
    for (int i = 0; i < 4; ++i) step(70.0F);
    step(70.0F, false);
    for (int i = 0; i < 4; ++i) step(70.0F);
    EXPECT_TRUE(controller.hasFault());
}

}  // namespace
