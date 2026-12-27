#pragma once

#include <cmath>

// A portable rule engine: no Arduino dependencies and no hardware control.
// Inputs and limits must come from calibrated sensors and a healthy reference model.
enum class State { Uncalibrated, SensorError, UnknownLoad, LowLight, Normal, LossCandidate };

struct Sample {
    float voltage, current, temp, light, expected;
    bool valid, loadKnown;
};

struct Config {
    bool calibrated;
    float lightFloor, powerFloor, enterLoss, clearLoss, tempLimit;
    unsigned persist;
};

struct Result {
    State state;
    bool thermal;
    float actual, residual;
};

class Diagnosis {
public:
    explicit Diagnosis(Config config) : config_(config) {}

    Result step(const Sample& sample) {
        if (!configurationValid()) {
            reset();
            return {State::Uncalibrated, false, NAN, NAN};
        }
        if (!sample.valid || !measurementsValid(sample)) {
            reset();
            return {State::SensorError, false, NAN, NAN};
        }

        const float power = sample.voltage * sample.current;
        if (!std::isfinite(power)) {
            reset();
            return {State::SensorError, false, NAN, NAN};
        }

        const bool thermal = sample.temp >= config_.tempLimit;
        // Unknown load or insufficient light makes loss inference unreliable.
        if (!sample.loadKnown) return gated(State::UnknownLoad, thermal, power);
        if (sample.light < config_.lightFloor) return gated(State::LowLight, thermal, power);
        if (!std::isfinite(sample.expected) || sample.expected < config_.powerFloor) {
            return gated(State::Uncalibrated, thermal, power);
        }

        const float residual = (sample.expected - power) / sample.expected;
        if (!std::isfinite(residual)) return gated(State::Uncalibrated, thermal, power);
        updateAlarm(residual);
        return {alarm_ ? State::LossCandidate : State::Normal, thermal, power, residual};
    }

    // Invalid or incomparable measurements interrupt consecutive evidence.
    void reset() {
        bad_ = good_ = 0;
        alarm_ = false;
    }

private:
    Config config_;
    unsigned bad_ = 0, good_ = 0;
    bool alarm_ = false;

    bool configurationValid() const {
        const Config& c = config_;
        return c.calibrated && std::isfinite(c.lightFloor) && c.lightFloor >= 0 &&
               c.lightFloor <= 1 && std::isfinite(c.powerFloor) && c.powerFloor > 0 &&
               std::isfinite(c.enterLoss) && std::isfinite(c.clearLoss) &&
               c.enterLoss > c.clearLoss && c.clearLoss >= 0 && c.enterLoss <= 1 &&
               std::isfinite(c.tempLimit) && c.persist > 0;
    }

    static bool measurementsValid(const Sample& s) {
        return std::isfinite(s.voltage) && std::isfinite(s.current) &&
               std::isfinite(s.temp) && std::isfinite(s.light) &&
               s.voltage >= 0 && s.current >= 0 && s.light >= 0 && s.light <= 1;
    }

    Result gated(State state, bool thermal, float power) {
        reset();
        return {state, thermal, power, NAN};
    }

    void updateAlarm(float residual) {
        if (residual >= config_.enterLoss) {
            good_ = 0;
            if (bad_ < config_.persist) ++bad_;
            if (bad_ >= config_.persist) alarm_ = true;
        } else if (residual <= config_.clearLoss) {
            bad_ = 0;
            if (good_ < config_.persist) ++good_;
            if (good_ >= config_.persist) alarm_ = false;
        } else {
            // Hysteresis: retain alarm state, but break consecutive counts.
            bad_ = good_ = 0;
        }
    }
};

inline const char* name(State state) {
    switch (state) {
        case State::Uncalibrated: return "UNCALIBRATED";
        case State::SensorError: return "SENSOR_ERROR";
        case State::UnknownLoad: return "UNKNOWN_LOAD";
        case State::LowLight: return "LOW_LIGHT";
        case State::Normal: return "NORMAL_OR_PENDING";
        case State::LossCandidate: return "LOSS_CANDIDATE";
    }
    return "UNKNOWN";
}
