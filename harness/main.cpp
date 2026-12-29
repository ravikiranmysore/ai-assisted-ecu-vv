// Runs every CSV scenario against the controller and writes report.html.
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "fan_controller.h"

namespace fs = std::filesystem;

struct FakeSensor : ITempSensor {
    SensorReading value{0.0F, true};
    SensorReading read() override { return value; }
};

struct FakeFan : IFan {
    bool on = false;
    void set(bool v) override { on = v; }
};

// Columns: time_ms,temp_c,sensor_ok,expected_fan,expected_fault (flags 0/1)
// Returns an empty string on pass, otherwise the first problem found.
std::string runScenario(const fs::path& file) {
    std::ifstream in(file);
    std::string line;
    if (!std::getline(in, line)) return "file is empty or unreadable";

    FakeSensor sensor;
    FakeFan fan;
    FanController controller(sensor, fan);
    int row = 1;
    int steps = 0;

    while (std::getline(in, line)) {
        ++row;
        if (line.empty() || line == "\r") continue;
        std::replace(line.begin(), line.end(), ',', ' ');
        std::istringstream fields(line);
        long timeMs = 0;
        float temp = 0.0F;
        int ok = 0, expFan = 0, expFault = 0;
        std::string extra;
        if (!(fields >> timeMs >> temp >> ok >> expFan >> expFault) ||
            (fields >> extra)) {
            return "bad data in row " + std::to_string(row);
        }
        if (timeMs != steps * 100L) {
            return "time is not in 100 ms steps, row " + std::to_string(row);
        }
        sensor.value = {temp, ok != 0};
        controller.step();
        ++steps;
        if (fan.on != (expFan != 0)) {
            return "wrong fan state in row " + std::to_string(row);
        }
        if (controller.hasFault() != (expFault != 0)) {
            return "wrong fault status in row " + std::to_string(row);
        }
    }
    return steps > 0 ? "" : "no data rows";
}

int main(int argc, char** argv) {
    const fs::path dir = argc > 1 ? fs::path(argv[1]) : fs::path(SCENARIO_DIR);
    std::vector<fs::path> files;
    std::error_code error;
    for (const auto& entry : fs::directory_iterator(dir, error)) {
        if (entry.path().extension() == ".csv") files.push_back(entry.path());
    }
    if (files.empty()) {
        std::cerr << "No scenarios found\n";
        return 1;
    }
    std::sort(files.begin(), files.end());

    std::ofstream report("report.html");
    report << "<!doctype html><meta charset=\"utf-8\"><title>Report</title>\n"
              "<h1>Scenario report</h1>\n<table border=\"1\" cellpadding=\"6\">\n"
              "<tr><th>Scenario</th><th>Result</th><th>Details</th></tr>\n";
    int failed = 0;
    for (const auto& file : files) {
        const std::string problem = runScenario(file);
        const char* result = problem.empty() ? "PASS" : "FAIL";
        if (!problem.empty()) ++failed;
        const std::string name = file.filename().string();
        std::cout << result << "  " << name << "  " << problem << '\n';
        report << "<tr><td>" << name << "</td><td>" << result << "</td><td>"
               << problem << "</td></tr>\n";
    }
    report << "</table>\n";
    std::cout << files.size() - failed << " of " << files.size() << " passed\n";
    return failed == 0 ? 0 : 1;
}
