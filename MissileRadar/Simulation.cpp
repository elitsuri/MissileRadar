#include "Simulation.h"
#include "SimulationConfig.h"
#include <algorithm>
#include <QDateTime>

Simulation::Simulation(QObject* parent)
    : QObject(parent),
      isRunning_(false),
      nextMissileId_(1),
      speedMultiplier_(1.0),
      lastUpdateTime_(0.0) {
    
    updateTimer_ = new QTimer(this);
    connect(updateTimer_, &QTimer::timeout, this, &Simulation::updateSimulation);
    
    int interval = SimulationConfig::getInstance().getUpdateIntervalMs();
    updateTimer_->setInterval(interval);
}

Simulation::~Simulation() {
    pause();
}

void Simulation::start() {
    if (!isRunning_) {
        isRunning_ = true;
        lastUpdateTime_ = QDateTime::currentMSecsSinceEpoch() / 1000.0;
        updateTimer_->start();
        emit simulationStarted();
    }
}

void Simulation::pause() {
    if (isRunning_) {
        isRunning_ = false;
        updateTimer_->stop();
        emit simulationPaused();
    }
}

void Simulation::reset() {
    pause();
    missiles_.clear();
    nextMissileId_ = 1;
    emit simulationReset();
    emit simulationUpdated();
}

void Simulation::addRandomMissile() {
    auto missile = factory_.createRandomMissile(nextMissileId_++);
    int id = missile->getId();
    missiles_.push_back(std::move(missile));
    emit missileAdded(id);
    emit simulationUpdated();
}

void Simulation::addMissile(MissileType type) {
    auto missile = factory_.createMissile(type, nextMissileId_++);
    int id = missile->getId();
    missiles_.push_back(std::move(missile));
    emit missileAdded(id);
    emit simulationUpdated();
}

void Simulation::setSpeedMultiplier(double multiplier) {
    speedMultiplier_ = std::max(0.1, std::min(multiplier, 5.0));
}

void Simulation::updateSimulation() {
    if (!isRunning_) {
        return;
    }
    
    double currentTime = QDateTime::currentMSecsSinceEpoch() / 1000.0;
    double deltaTime = (currentTime - lastUpdateTime_) * speedMultiplier_;
    lastUpdateTime_ = currentTime;
    
    // Update all missiles
    for (auto& missile : missiles_) {
        if (missile) {
            missile->update(deltaTime);
            
            // Check if out of range
            double radarRange = SimulationConfig::getInstance().getRadarRange();
            if (missile->distanceFrom(0, 0) > radarRange * 1.2) {
                missile->setStatus(MissileStatus::Lost);
            }
        }
    }
    
    // Remove lost missiles
    removeLostMissiles();
    
    emit simulationUpdated();
}

void Simulation::removeLostMissiles() {
    auto it = std::remove_if(missiles_.begin(), missiles_.end(),
        [](const std::unique_ptr<Missile>& m) {
            return m && m->getStatus() == MissileStatus::Lost;
        });
    
    if (it != missiles_.end()) {
        missiles_.erase(it, missiles_.end());
    }
}
