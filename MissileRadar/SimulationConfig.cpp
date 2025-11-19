#include "SimulationConfig.h"

SimulationConfig::SimulationConfig()
    : radarRange_(600.0),
      updateIntervalMs_(50),
      simulationSpeed_(1.0),
      defenseX_(0.0),
      defenseY_(0.0) {
}

SimulationConfig& SimulationConfig::getInstance() {
    static SimulationConfig instance;
    return instance;
}

double SimulationConfig::getRadarRange() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return radarRange_;
}

int SimulationConfig::getUpdateIntervalMs() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return updateIntervalMs_;
}

double SimulationConfig::getSimulationSpeed() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return simulationSpeed_;
}

double SimulationConfig::getDefenseX() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return defenseX_;
}

double SimulationConfig::getDefenseY() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return defenseY_;
}

void SimulationConfig::setRadarRange(double range) {
    std::lock_guard<std::mutex> lock(mutex_);
    radarRange_ = range;
}

void SimulationConfig::setUpdateIntervalMs(int interval) {
    std::lock_guard<std::mutex> lock(mutex_);
    updateIntervalMs_ = interval;
}

void SimulationConfig::setSimulationSpeed(double speed) {
    std::lock_guard<std::mutex> lock(mutex_);
    simulationSpeed_ = speed;
}

void SimulationConfig::setDefensePosition(double x, double y) {
    std::lock_guard<std::mutex> lock(mutex_);
    defenseX_ = x;
    defenseY_ = y;
}
