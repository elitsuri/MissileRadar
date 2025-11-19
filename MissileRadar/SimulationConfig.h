#ifndef SIMULATIONCONFIG_H
#define SIMULATIONCONFIG_H

#include <mutex>

// Singleton Pattern (thread-safe Meyers Singleton)
class SimulationConfig {
public:
    // Delete copy constructor and assignment operator
    SimulationConfig(const SimulationConfig&) = delete;
    SimulationConfig& operator=(const SimulationConfig&) = delete;
    
    // Get singleton instance
    static SimulationConfig& getInstance();
    
    // Getters
    double getRadarRange() const;
    int getUpdateIntervalMs() const;
    double getSimulationSpeed() const;
    double getDefenseX() const;
    double getDefenseY() const;
    
    // Setters
    void setRadarRange(double range);
    void setUpdateIntervalMs(int interval);
    void setSimulationSpeed(double speed);
    void setDefensePosition(double x, double y);

private:
    SimulationConfig(); // Private constructor
    
    mutable std::mutex mutex_;
    double radarRange_;
    int updateIntervalMs_;
    double simulationSpeed_;
    double defenseX_;
    double defenseY_;
};

#endif // SIMULATIONCONFIG_H
