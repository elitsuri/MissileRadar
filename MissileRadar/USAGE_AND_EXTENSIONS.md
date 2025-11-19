# Usage Examples and Extension Guide

## Basic Usage Examples

### Example 1: Creating Custom Missiles

```cpp
// In your code
#include "MissileFactory.h"

MissileFactory factory;

// Create specific missile type
auto shortRange = factory.createMissile(MissileType::ShortRange, 1);
auto longRange = factory.createMissile(MissileType::LongRange, 2);
auto ballistic = factory.createMissile(MissileType::Ballistic, 3);

// Create random missile
auto random = factory.createRandomMissile(4);
```

### Example 2: Switching Tracking Strategies

```cpp
#include "Tracker.h"
#include "SimpleDistanceStrategy.h"
#include "AltitudeSensitiveStrategy.h"

Tracker tracker;

// Use simple distance strategy
tracker.setStrategy(
    std::make_unique<SimpleDistanceStrategy>(0.0, 0.0, 600.0)
);

// Evaluate threat
double threat = tracker.evaluateMissileThreat(missile);

// Switch to altitude-sensitive strategy
tracker.setStrategy(
    std::make_unique<AltitudeSensitiveStrategy>(0.0, 0.0, 600.0, 5000.0)
);
```

### Example 3: Controlling Simulation

```cpp
#include "Simulation.h"

Simulation sim;

// Start simulation
sim.start();

// Add missiles
sim.addRandomMissile();
sim.addMissile(MissileType::LongRange);

// Adjust speed
sim.setSpeedMultiplier(2.0);  // 2x speed

// Pause
sim.pause();

// Reset
sim.reset();
```

### Example 4: Accessing Configuration

```cpp
#include "SimulationConfig.h"

auto& config = SimulationConfig::getInstance();

// Read configuration
double range = config.getRadarRange();
int interval = config.getUpdateIntervalMs();

// Modify configuration
config.setRadarRange(800.0);
config.setSimulationSpeed(1.5);
config.setDefensePosition(100.0, 50.0);
```

---

## Extension Examples

### Extension 1: Add New Missile Type

#### Step 1: Define new missile type in Missile.h

```cpp
// Add to enum
enum class MissileType {
    ShortRange,
    LongRange,
    Ballistic,
    CruiseMissile  // NEW
};

// Add new class
class CruiseMissile : public Missile {
public:
    CruiseMissile(int id, double x, double y, double altitude, 
                  double speed, double heading);
    MissileType getType() const override { return MissileType::CruiseMissile; }
    std::string getTypeName() const override { return "Cruise"; }
};
```

#### Step 2: Implement in Missile.cpp

```cpp
CruiseMissile::CruiseMissile(int id, double x, double y, double altitude, 
                             double speed, double heading)
    : Missile(id, x, y, altitude, speed, heading) {
}
```

#### Step 3: Update Factory in MissileFactory.cpp

```cpp
std::unique_ptr<Missile> MissileFactory::createMissile(MissileType type, int id) {
    // ... existing code ...
    
    switch (type) {
        // ... existing cases ...
        case MissileType::CruiseMissile:
            return std::make_unique<CruiseMissile>(
                id, x, y, altitude * 0.3, speed * 0.5, heading
            );
        default:
            return std::make_unique<ShortRangeMissile>(id, x, y, altitude, speed, heading);
    }
}

std::unique_ptr<Missile> MissileFactory::createRandomMissile(int id) {
    std::uniform_int_distribution<int> typeDist(0, 3);  // Changed from 2 to 3
    MissileType type = static_cast<MissileType>(typeDist(rng_));
    return createMissile(type, id);
}
```

---

### Extension 2: Add Speed-Based Tracking Strategy

#### Step 1: Create new strategy header (SpeedBasedStrategy.h)

```cpp
#ifndef SPEEDBASEDSTRATEGY_H
#define SPEEDBASEDSTRATEGY_H

#include "ITrackingStrategy.h"

class SpeedBasedStrategy : public ITrackingStrategy {
public:
    SpeedBasedStrategy(double defenseX = 0.0, double defenseY = 0.0,
                      double maxRange = 600.0, double criticalSpeed = 150.0);
    
    double evaluateThreat(const Missile& missile) const override;
    const char* getStrategyName() const override { return "Speed Based"; }

private:
    double defenseX_;
    double defenseY_;
    double maxRange_;
    double criticalSpeed_;
};

#endif // SPEEDBASEDSTRATEGY_H
```

#### Step 2: Implement (SpeedBasedStrategy.cpp)

```cpp
#include "SpeedBasedStrategy.h"
#include "Missile.h"
#include <algorithm>

SpeedBasedStrategy::SpeedBasedStrategy(double defenseX, double defenseY,
                                       double maxRange, double criticalSpeed)
    : defenseX_(defenseX), defenseY_(defenseY), 
      maxRange_(maxRange), criticalSpeed_(criticalSpeed) {
}

double SpeedBasedStrategy::evaluateThreat(const Missile& missile) const {
    double distance = missile.distanceFrom(defenseX_, defenseY_);
    
    if (distance >= maxRange_) {
        return 0.0;
    }
    
    // Distance component
    double distanceThreat = 1.0 - (distance / maxRange_);
    
    // Speed component (faster missiles are more threatening)
    double speedFactor = std::min(missile.getSpeed() / criticalSpeed_, 1.0);
    
    // Combined threat: 60% distance + 40% speed
    double threatLevel = 0.6 * distanceThreat + 0.4 * speedFactor;
    
    return std::clamp(threatLevel, 0.0, 1.0);
}
```

#### Step 3: Add to MainWindow

```cpp
// In MainWindow.cpp, modify createCentralWidget()
strategyCombo_->addItem("Simple Distance");
strategyCombo_->addItem("Altitude Sensitive");
strategyCombo_->addItem("Speed Based");  // NEW

// In onStrategyChanged()
void MainWindow::onStrategyChanged(int index) {
    if (index == 0) {
        simulation_->getTracker().setStrategy(
            std::make_unique<SimpleDistanceStrategy>());
    } else if (index == 1) {
        simulation_->getTracker().setStrategy(
            std::make_unique<AltitudeSensitiveStrategy>());
    } else if (index == 2) {
        simulation_->getTracker().setStrategy(
            std::make_unique<SpeedBasedStrategy>());  // NEW
    }
}
```

---

### Extension 3: Add Missile Interception Feature

#### Step 1: Add interception to Missile class

```cpp
// In Missile.h
class Missile {
public:
    // ... existing methods ...
    
    void intercept() { status_ = MissileStatus::Intercepted; }
    bool canIntercept() const { 
        return status_ == MissileStatus::Tracking || 
               status_ == MissileStatus::Launched; 
    }
};
```

#### Step 2: Add interception logic to Simulation

```cpp
// In Simulation.h
class Simulation : public QObject {
    // ... existing code ...
    
public:
    void interceptMissile(int missileId);
    void autoInterceptHighThreats();
    
signals:
    void missileIntercepted(int id);
};

// In Simulation.cpp
void Simulation::interceptMissile(int missileId) {
    auto it = std::find_if(missiles_.begin(), missiles_.end(),
        [missileId](const std::unique_ptr<Missile>& m) {
            return m && m->getId() == missileId;
        });
    
    if (it != missiles_.end() && (*it)->canIntercept()) {
        (*it)->intercept();
        emit missileIntercepted(missileId);
        emit simulationUpdated();
    }
}

void Simulation::autoInterceptHighThreats() {
    for (auto& missile : missiles_) {
        if (!missile || !missile->canIntercept()) continue;
        
        double threat = tracker_.evaluateMissileThreat(*missile);
        if (threat >= 0.8) {  // High threat threshold
            missile->intercept();
            emit missileIntercepted(missile->getId());
        }
    }
    emit simulationUpdated();
}
```

#### Step 3: Add UI button

```cpp
// In MainWindow.cpp
QPushButton* interceptButton = new QPushButton("Auto Intercept High Threats");
connect(interceptButton, &QPushButton::clicked, [this]() {
    simulation_->autoInterceptHighThreats();
});
controlLayout->addWidget(interceptButton);
```

---

### Extension 4: Add Trajectory Prediction

#### Step 1: Add prediction to Missile class

```cpp
// In Missile.h
class Missile {
public:
    // ... existing methods ...
    
    // Predict position after time
    std::pair<double, double> predictPosition(double seconds) const;
    
    // Get estimated impact point
    std::pair<double, double> getImpactPoint(double targetX, double targetY) const;
};

// In Missile.cpp
std::pair<double, double> Missile::predictPosition(double seconds) const {
    double headingRad = heading_ * M_PI / 180.0;
    double futureX = x_ + speed_ * std::cos(headingRad) * seconds;
    double futureY = y_ + speed_ * std::sin(headingRad) * seconds;
    return {futureX, futureY};
}

std::pair<double, double> Missile::getImpactPoint(double targetX, 
                                                   double targetY) const {
    // Calculate time to impact
    double dx = targetX - x_;
    double dy = targetY - y_;
    double distance = std::sqrt(dx * dx + dy * dy);
    double timeToImpact = distance / speed_;
    
    return predictPosition(timeToImpact);
}
```

#### Step 2: Visualize in RadarWidget

```cpp
// In RadarWidget.cpp, add to drawMissiles()
void RadarWidget::drawMissiles(QPainter& painter) {
    // ... existing code ...
    
    // Draw prediction trail
    if (showTrails_) {
        QPen predictionPen(color, 1, Qt::DashLine);
        painter.setPen(predictionPen);
        
        for (double t = 1.0; t <= 5.0; t += 1.0) {
            auto [futureX, futureY] = missile->predictPosition(t);
            int px = centerX + static_cast<int>(futureX * scale);
            int py = centerY + static_cast<int>(futureY * scale);
            painter.drawEllipse(px - 2, py - 2, 4, 4);
        }
    }
}
```

---

### Extension 5: Add Data Export

#### Step 1: Add export functionality to Simulation

```cpp
// In Simulation.h
#include <fstream>

class Simulation : public QObject {
public:
    // ... existing methods ...
    
    void exportToCSV(const std::string& filename) const;
    void exportToJSON(const std::string& filename) const;
};

// In Simulation.cpp
void Simulation::exportToCSV(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file) return;
    
    // Header
    file << "ID,Type,X,Y,Altitude,Speed,Heading,Status,Threat\n";
    
    // Data
    for (const auto& missile : missiles_) {
        if (!missile) continue;
        
        double threat = tracker_.evaluateMissileThreat(*missile);
        
        file << missile->getId() << ","
             << missile->getTypeName() << ","
             << missile->getX() << ","
             << missile->getY() << ","
             << missile->getAltitude() << ","
             << missile->getSpeed() << ","
             << missile->getHeading() << ","
             << static_cast<int>(missile->getStatus()) << ","
             << threat << "\n";
    }
    
    file.close();
}
```

#### Step 2: Add menu action

```cpp
// In MainWindow.cpp
QAction* exportAction = fileMenu->addAction("Export to CSV");
connect(exportAction, &QAction::triggered, [this]() {
    QString filename = QFileDialog::getSaveFileName(
        this, "Export Missile Data", "", "CSV Files (*.csv)"
    );
    if (!filename.isEmpty()) {
        simulation_->exportToCSV(filename.toStdString());
    }
});
```

---

### Extension 6: Add Multiple Defense Points

#### Step 1: Modify SimulationConfig

```cpp
// In SimulationConfig.h
class SimulationConfig {
public:
    // ... existing methods ...
    
    void addDefensePoint(double x, double y, const std::string& name);
    void removeDefensePoint(size_t index);
    const std::vector<DefensePoint>& getDefensePoints() const;
    
private:
    struct DefensePoint {
        double x;
        double y;
        std::string name;
    };
    std::vector<DefensePoint> defensePoints_;
};
```

#### Step 2: Update Strategies

```cpp
// Modify strategies to consider multiple defense points
class MultiPointStrategy : public ITrackingStrategy {
public:
    double evaluateThreat(const Missile& missile) const override {
        auto& config = SimulationConfig::getInstance();
        auto& points = config.getDefensePoints();
        
        double maxThreat = 0.0;
        for (const auto& point : points) {
            double distance = missile.distanceFrom(point.x, point.y);
            double threat = 1.0 - (distance / maxRange_);
            maxThreat = std::max(maxThreat, threat);
        }
        
        return std::clamp(maxThreat, 0.0, 1.0);
    }
};
```

---

## Advanced Customization

### Custom Missile Behavior

Override `update()` method for complex trajectories:

```cpp
class ZigZagMissile : public Missile {
private:
    double zigzagAmplitude_ = 50.0;
    double zigzagFrequency_ = 0.5;
    double time_ = 0.0;
    
public:
    void update(double deltaTime) override {
        time_ += deltaTime;
        
        // Base movement
        Missile::update(deltaTime);
        
        // Add zigzag
        double offset = zigzagAmplitude_ * std::sin(zigzagFrequency_ * time_);
        x_ += offset * deltaTime;
    }
};
```

### Custom Visualization

Create custom radar display:

```cpp
class ThermalRadarWidget : public RadarWidget {
protected:
    void paintEvent(QPaintEvent* event) override {
        QPainter painter(this);
        
        // Draw heat map based on threat density
        drawThreatHeatMap(painter);
        
        // Call base implementation
        RadarWidget::paintEvent(event);
    }
    
private:
    void drawThreatHeatMap(QPainter& painter) {
        // Implementation
    }
};
```

---

## Debugging Tips

### Enable Debug Output

```cpp
// In Simulation.cpp
void Simulation::updateSimulation() {
    #ifdef DEBUG_OUTPUT
    qDebug() << "Updating" << missiles_.size() << "missiles";
    #endif
    
    // ... update logic ...
}
```

### Compile with debug info:
```bash
cmake -DCMAKE_BUILD_TYPE=Debug ..
cmake --build .
```

### Add Logging

```cpp
#include <QDebug>

qDebug() << "Missile" << missile->getId() 
         << "threat level:" << threat;
```

---

## Performance Optimization

### Use Object Pooling for Missiles

```cpp
class MissilePool {
private:
    std::vector<std::unique_ptr<Missile>> pool_;
    
public:
    std::unique_ptr<Missile> acquire() {
        if (!pool_.empty()) {
            auto missile = std::move(pool_.back());
            pool_.pop_back();
            return missile;
        }
        return std::make_unique<ShortRangeMissile>(/*...*/);
    }
    
    void release(std::unique_ptr<Missile> missile) {
        missile->setStatus(MissileStatus::Lost);
        pool_.push_back(std::move(missile));
    }
};
```

### Spatial Partitioning

For large numbers of missiles, implement quadtree or grid-based spatial partitioning.

---

## Conclusion

The system is designed for easy extension. Follow the patterns demonstrated above to add new features while maintaining code quality and architecture.
