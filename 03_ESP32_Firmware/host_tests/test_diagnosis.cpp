#include "../Diagnostic_Demo/diagnosis.h"
#include <cstdlib>
#include <iostream>
#include <limits>

namespace {
unsigned checks = 0;
void check(bool condition, const char* description) {
    ++checks;
    if (!condition) {
        std::cerr << "FAIL: " << description << '\n';
        std::exit(EXIT_FAILURE);
    }
}
const Config config{true, .2f, .1f, .3f, .15f, 65, 3};
const Sample healthy{5, .4f, 30, .8f, 2, true, true};
const Sample loss{4, .2f, 30, .8f, 2, true, true};
}

int main() {
    Diagnosis engine(config);
    check(engine.step(healthy).state == State::Normal, "healthy");
    check(engine.step(loss).state == State::Normal, "one loss is pending");
    check(engine.step(loss).state == State::Normal, "two losses are pending");
    check(engine.step(loss).state == State::LossCandidate, "persistent loss");
    Sample hot = loss;
    hot.temp = 70;
    const auto mixed = engine.step(hot);
    check(mixed.thermal && mixed.state == State::LossCandidate, "independent thermal flag");

    Sample deadband = healthy;
    deadband.current = .31f; // 22.5% residual, between clear and enter thresholds
    check(engine.step(healthy).state == State::LossCandidate, "one recovery");
    check(engine.step(deadband).state == State::LossCandidate, "hysteresis retains alarm");
    check(engine.step(healthy).state == State::LossCandidate, "recovery count restarts");
    check(engine.step(healthy).state == State::LossCandidate, "two recoveries");
    check(engine.step(healthy).state == State::Normal, "persistent recovery");

    auto low = hot;
    low.light = .1f;
    check(engine.step(loss).state == State::Normal, "new loss");
    const auto lowResult = engine.step(low);
    check(lowResult.state == State::LowLight && lowResult.thermal, "low light retains thermal flag");
    check(std::isnan(lowResult.residual), "gated residual absent");
    check(engine.step(loss).state == State::Normal, "invalid run interrupted");
    check(engine.step(loss).state == State::Normal, "second new loss");
    check(engine.step(loss).state == State::LossCandidate, "third new loss");

    auto invalid = healthy;
    invalid.valid = false;
    check(engine.step(invalid).state == State::SensorError, "invalid flag");
    invalid = healthy;
    invalid.voltage = NAN;
    check(engine.step(invalid).state == State::SensorError, "NaN voltage");
    invalid = healthy;
    invalid.current = -1;
    check(engine.step(invalid).state == State::SensorError, "negative current");
    invalid = healthy;
    invalid.light = 1.1f;
    check(engine.step(invalid).state == State::SensorError, "light range");
    invalid = healthy;
    invalid.voltage = std::numeric_limits<float>::max();
    invalid.current = 2;
    check(engine.step(invalid).state == State::SensorError, "power overflow");

    auto unknown = healthy;
    unknown.loadKnown = false;
    check(engine.step(unknown).state == State::UnknownLoad, "unknown load");
    auto unfit = healthy;
    unfit.expected = 0;
    check(engine.step(unfit).state == State::Uncalibrated, "zero denominator");
    unfit.expected = NAN;
    check(engine.step(unfit).state == State::Uncalibrated, "missing prediction");

    auto badConfig = config;
    badConfig.calibrated = false;
    check(Diagnosis(badConfig).step(healthy).state == State::Uncalibrated, "not calibrated");
    badConfig = config;
    badConfig.persist = 0;
    check(Diagnosis(badConfig).step(healthy).state == State::Uncalibrated, "zero persistence");
    badConfig = config;
    badConfig.clearLoss = badConfig.enterLoss;
    check(Diagnosis(badConfig).step(healthy).state == State::Uncalibrated, "invalid hysteresis");

    engine.reset();
    const auto normal = engine.step(healthy);
    check(std::fabs(normal.actual - 2.0f) < .0001f, "power calculation");
    check(std::fabs(normal.residual) < .0001f, "healthy residual");
    std::cout << "PASS: " << checks << " synthetic host checks; no hardware or ML performance measured.\n";
}
