#ifndef SIMULATION_H
#define SIMULATION_H

#include "Missile.h"
#include "MissileFactory.h"
#include "Tracker.h"
#include <QObject>
#include <QTimer>
#include <vector>
#include <memory>
#include <optional>

// Observer Pattern using Qt signals/slots
class Simulation : public QObject {
    Q_OBJECT

public:
    explicit Simulation(QObject* parent = nullptr);
    ~Simulation();
    
    // Simulation control
    void start();
    void pause();
    void reset();
    bool isRunning() const { return isRunning_; }
    
    // Missile management
    void addRandomMissile();
    void addMissile(MissileType type);
    const std::vector<std::unique_ptr<Missile>>& getMissiles() const { return missiles_; }
    
    // Tracker access
    Tracker& getTracker() { return tracker_; }
    const Tracker& getTracker() const { return tracker_; }
    
    // Simulation speed
    void setSpeedMultiplier(double multiplier);
    double getSpeedMultiplier() const { return speedMultiplier_; }

signals:
    // Notify observers of changes
    void simulationUpdated();
    void missileAdded(int id);
    void missileRemoved(int id);
    void simulationStarted();
    void simulationPaused();
    void simulationReset();

private slots:
    void updateSimulation();

private:
    void removeLostMissiles();
    
    std::vector<std::unique_ptr<Missile>> missiles_;
    MissileFactory factory_;
    Tracker tracker_;
    QTimer* updateTimer_;
    bool isRunning_;
    int nextMissileId_;
    double speedMultiplier_;
    double lastUpdateTime_;
};

#endif // SIMULATION_H
