# Design Patterns Documentation

This document explains the design patterns implemented in the Missile Tracker System.

## 1. Factory Method Pattern

### Purpose
Create missile objects without specifying exact classes.

### Implementation
**Class:** `MissileFactory`

**Location:** `MissileFactory.h/cpp`

**Usage:**
```cpp
MissileFactory factory;

// Create specific type
auto missile = factory.createMissile(MissileType::LongRange, id);

// Create random type
auto randomMissile = factory.createRandomMissile(id);
```

### Benefits
- Centralized object creation
- Easy to add new missile types
- Encapsulates creation logic
- Supports random generation with proper parameters per type

### Class Hierarchy
```
Missile (abstract base)
├── ShortRangeMissile
├── LongRangeMissile
└── BallisticMissile
```

---

## 2. Strategy Pattern

### Purpose
Define a family of algorithms (tracking strategies) and make them interchangeable.

### Implementation
**Interface:** `ITrackingStrategy`

**Concrete Strategies:**
- `SimpleDistanceStrategy` - Distance-based threat evaluation
- `AltitudeSensitiveStrategy` - Distance + altitude evaluation

**Context:** `Tracker`

**Location:** `ITrackingStrategy.h`, `SimpleDistanceStrategy.h/cpp`, `AltitudeSensitiveStrategy.h/cpp`, `Tracker.h/cpp`

**Usage:**
```cpp
Tracker tracker;

// Use distance strategy
tracker.setStrategy(std::make_unique<SimpleDistanceStrategy>());

// Switch to altitude-sensitive strategy at runtime
tracker.setStrategy(std::make_unique<AltitudeSensitiveStrategy>());

// Evaluate threat
double threat = tracker.evaluateMissileThreat(missile);
```

### Benefits
- Runtime strategy switching
- Easy to add new tracking algorithms
- Separates algorithm implementation from usage
- Clean interface for different threat evaluation methods

### Strategy Comparison

**SimpleDistanceStrategy:**
- Threat = 1.0 - (distance / maxRange)
- Simple and fast
- Good for basic tracking

**AltitudeSensitiveStrategy:**
- Considers optimal altitude (5000m)
- Weighted calculation: 70% distance + 30% altitude
- More sophisticated threat assessment

---

## 3. Singleton Pattern

### Purpose
Ensure only one instance of configuration exists globally.

### Implementation
**Class:** `SimulationConfig`

**Pattern:** Thread-safe Meyers Singleton

**Location:** `SimulationConfig.h/cpp`

**Usage:**
```cpp
// Get instance
auto& config = SimulationConfig::getInstance();

// Access configuration
double range = config.getRadarRange();
config.setSimulationSpeed(2.0);
```

### Thread Safety
```cpp
SimulationConfig& SimulationConfig::getInstance() {
    static SimulationConfig instance;  // Thread-safe in C++11+
    return instance;
}

// All getters/setters use mutex
double SimulationConfig::getRadarRange() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return radarRange_;
}
```

### Benefits
- Single point of configuration access
- Thread-safe implementation
- Lazy initialization
- No manual memory management

### Configuration Parameters
- Radar range
- Update interval (ms)
- Simulation speed multiplier
- Defense position (x, y)

---

## 4. Observer Pattern

### Purpose
Notify multiple observers when simulation state changes.

### Implementation
**Subject:** `Simulation` (QObject-based)

**Observers:** GUI components (MainWindow, RadarWidget, MissileListModel)

**Mechanism:** Qt signals and slots

**Location:** `Simulation.h/cpp`, GUI classes

**Usage:**
```cpp
// Subject emits signals
class Simulation : public QObject {
    Q_OBJECT
signals:
    void simulationUpdated();
    void missileAdded(int id);
    void missileRemoved(int id);
};

// Observers connect to signals
connect(simulation, &Simulation::simulationUpdated, 
        this, &MainWindow::onSimulationUpdated);
```

### Benefits
- Loose coupling between simulation and GUI
- Multiple observers can react to same event
- Qt's signal/slot mechanism is type-safe
- Automatic connection management

### Signal Flow
```
Simulation
    │
    ├─ simulationUpdated() ──→ MainWindow::onSimulationUpdated()
    │                      ──→ RadarWidget::update()
    │                      ──→ MissileListModel::refresh()
    │
    ├─ missileAdded()     ──→ Log/Statistics
    │
    └─ simulationReset()  ──→ Reset GUI components
```

---

## 5. Model-View-Controller (MVC)

### Purpose
Separate data, presentation, and control logic.

### Implementation

**Model:** `MissileListModel` (extends QAbstractTableModel)

**View:** `QTableView`

**Controller:** `MainWindow`

**Location:** `MissileListModel.h/cpp`, `MainWindow.cpp`

### Architecture
```
┌─────────────────┐
│   MainWindow    │ ◄── Controller
│   (Controller)  │     User input, coordinates components
└────────┬────────┘
         │
    ┌────┴────┐
    │         │
┌───▼────┐ ┌─▼──────────┐
│ Model  │ │   View     │
│Missile │ │ QTableView │
│List    │ │            │
│Model   │ │            │
└────────┘ └────────────┘
```

### Model Implementation
```cpp
class MissileListModel : public QAbstractTableModel {
    // Data access
    int rowCount() const override;
    int columnCount() const override;
    QVariant data(const QModelIndex& index, int role) const override;
    
    // Updates
    void refresh();  // Notify view of changes
};
```

### Benefits
- Clear separation of concerns
- Qt automatically handles view updates
- Easy to add alternative views
- Testable model logic

---

## 6. RAII (Resource Acquisition Is Initialization)

### Purpose
Automatic resource management through object lifetime.

### Implementation
Throughout codebase using smart pointers and Qt parent-child relationships.

**Examples:**
```cpp
// Smart pointers for automatic cleanup
std::unique_ptr<Missile> missile = factory.createMissile(...);
std::unique_ptr<ITrackingStrategy> strategy = std::make_unique<...>();

// Qt parent-child for widget management
updateTimer_ = new QTimer(this);  // 'this' is parent
radarWidget_ = new RadarWidget();  // Deleted by parent

// STL containers with smart pointers
std::vector<std::unique_ptr<Missile>> missiles_;
```

### Benefits
- No manual new/delete
- Exception-safe resource management
- Clear ownership semantics
- Automatic cleanup when objects go out of scope

---

## Pattern Interactions

### How Patterns Work Together

1. **Factory creates objects** with proper initialization
   ```cpp
   auto missile = factory_.createMissile(type, id);
   ```

2. **Simulation stores objects** using RAII principles
   ```cpp
   missiles_.push_back(std::move(missile));
   ```

3. **Strategy evaluates** threat levels
   ```cpp
   double threat = tracker_.evaluateMissileThreat(*missile);
   ```

4. **Observer notifies** GUI of changes
   ```cpp
   emit simulationUpdated();
   ```

5. **MVC displays** data in table
   ```cpp
   model->refresh();  // View automatically updates
   ```

6. **Singleton provides** global configuration
   ```cpp
   double range = SimulationConfig::getInstance().getRadarRange();
   ```

---

## Adding New Features

### Adding a New Missile Type

1. Create new class inheriting from `Missile`
2. Implement `getType()` and `getTypeName()`
3. Add to `MissileType` enum
4. Update `MissileFactory::createMissile()`

```cpp
class HypersonicMissile : public Missile {
public:
    HypersonicMissile(int id, double x, double y, double altitude, 
                      double speed, double heading);
    MissileType getType() const override { return MissileType::Hypersonic; }
    std::string getTypeName() const override { return "Hypersonic"; }
};
```

### Adding a New Tracking Strategy

1. Create class implementing `ITrackingStrategy`
2. Implement `evaluateThreat()` and `getStrategyName()`
3. Add to strategy combo box in MainWindow

```cpp
class VelocityBasedStrategy : public ITrackingStrategy {
public:
    double evaluateThreat(const Missile& missile) const override {
        // Implementation considering velocity
        return threat;
    }
    const char* getStrategyName() const override { 
        return "Velocity Based"; 
    }
};
```

---

## Best Practices Demonstrated

1. **Prefer composition over inheritance**
   - Tracker uses Strategy rather than inheritance

2. **Program to interfaces, not implementations**
   - ITrackingStrategy interface allows flexibility

3. **Use smart pointers for ownership**
   - unique_ptr for exclusive ownership
   - shared_ptr when sharing needed

4. **RAII everywhere**
   - Automatic resource cleanup
   - Exception-safe code

5. **Const correctness**
   - Const methods where appropriate
   - Const references for parameters

6. **Modern C++ features**
   - auto keyword for type inference
   - Range-based for loops
   - Lambda functions
   - std::move semantics

---

## Performance Considerations

### Memory Management
- Smart pointers have minimal overhead
- No memory leaks with RAII
- Move semantics avoid copies

### Strategy Pattern
- Virtual function call overhead is negligible
- Strategy objects are lightweight

### Observer Pattern
- Qt's signal/slot is optimized
- Direct connections have minimal overhead

### Singleton
- Thread-safe without performance penalty in C++11+
- Mutex only when accessing shared data

---

## Testing Strategies

### Unit Testing Strategies
```cpp
// Test distance strategy
SimpleDistanceStrategy strategy;
MockMissile missile(0, 100, 100, 5000, 100, 45);
double threat = strategy.evaluateThreat(missile);
assert(threat >= 0.0 && threat <= 1.0);
```

### Integration Testing
```cpp
// Test factory + simulation integration
Simulation sim;
sim.addMissile(MissileType::ShortRange);
assert(sim.getMissiles().size() == 1);
```

---

## Conclusion

The project demonstrates professional use of design patterns to create maintainable, extensible, and efficient code. Each pattern serves a specific purpose and works together with others to create a cohesive system.
