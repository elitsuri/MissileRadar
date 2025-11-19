# Missile Tracker System

Professional missile tracking simulation system built with C++17, Qt 6, and design patterns.

## Features

- **Real-time missile simulation** with adjustable speed (0.1x - 5.0x)
- **Visual radar display** with sweeping line and color-coded threat levels
- **Multiple tracking strategies** (Strategy Pattern)
- **Factory pattern** for creating different missile types
- **Observer pattern** using Qt signals/slots
- **Thread-safe Singleton** for global configuration
- **MVC pattern** for missile data display
- **Comprehensive STL usage** (vector, unique_ptr, algorithms)

## Requirements

- CMake 3.16 or higher
- C++17 compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- Qt 6.x (or Qt 5.15+)

## Building the Project

### Linux/macOS

```bash
# Create build directory
mkdir build
cd build

# Configure
cmake ..

# Build
cmake --build .

# Run
./MissileTracker
```

### Windows (Visual Studio)

```bash
# Create build directory
mkdir build
cd build

# Configure
cmake .. -G "Visual Studio 16 2019"

# Build
cmake --build . --config Release

# Run
Release\MissileTracker.exe
```

## Project Structure

All files are in a single directory:

```
├── CMakeLists.txt                  # Build configuration
├── main.cpp                        # Application entry point
├── Missile.h/cpp                   # Base missile class
├── MissileFactory.h/cpp            # Factory pattern implementation
├── ITrackingStrategy.h             # Strategy pattern interface
├── SimpleDistanceStrategy.h/cpp    # Distance-based tracking
├── AltitudeSensitiveStrategy.h/cpp # Altitude-aware tracking
├── Tracker.h/cpp                   # Threat evaluation system
├── SimulationConfig.h/cpp          # Thread-safe Singleton
├── Simulation.h/cpp                # Main simulation engine
├── MissileListModel.h/cpp          # MVC pattern - Model
├── RadarWidget.h/cpp               # Custom radar display widget
├── MainWindow.h/cpp                # Main application window
└── README.md                       # This file
```

## Design Patterns Used

### 1. Factory Method Pattern
- **MissileFactory** creates different missile types
- Supports: ShortRange, LongRange, Ballistic missiles

### 2. Strategy Pattern
- **ITrackingStrategy** interface
- **SimpleDistanceStrategy** - Distance-based threat calculation
- **AltitudeSensitiveStrategy** - Distance + altitude threat calculation
- Strategies can be switched at runtime

### 3. Singleton Pattern
- **SimulationConfig** - Thread-safe Meyers Singleton
- Stores global configuration parameters

### 4. Observer Pattern
- **Simulation** class emits Qt signals
- **GUI components** observe and react to simulation changes

### 5. MVC Pattern
- **MissileListModel** - Data model
- **QTableView** - View component
- **MainWindow** - Controller

## Usage

### Controls

- **Start** - Begin simulation
- **Pause** - Pause simulation
- **Reset** - Clear all missiles and reset
- **Add Missile** - Add random missile to tracking

### Tracking Strategies

1. **Simple Distance**
   - Threat based on distance from defense point
   - Closer missiles = higher threat

2. **Altitude Sensitive**
   - Considers both distance and altitude
   - Missiles at optimal altitude (5000m) are most threatening

### Simulation Speed

Use the slider to adjust simulation speed from 0.1x to 5.0x

### Menu Options

**File**
- Exit - Close application

**View**
- Toggle Radar Grid - Show/hide radar grid lines
- Toggle Trails - Show/hide missile trails (feature placeholder)

**Simulation**
- Start/Pause/Reset - Control simulation

## Threat Color Coding

- **Red** - High threat (≥70%)
- **Orange** - Medium threat (40-70%)
- **Green** - Low threat (<40%)

## Key Classes

### Missile
Base class for all missile types with position, speed, altitude, and heading.

### MissileFactory
Creates missile objects using Factory Method pattern.

### Tracker
Evaluates missile threats using pluggable Strategy pattern.

### Simulation
Main engine that manages missiles and updates their positions.

### RadarWidget
Custom Qt widget that displays radar with sweeping line and missile blips.

### MainWindow
Main application window coordinating all GUI components.

## STL Usage

- `std::vector` - Dynamic missile storage
- `std::unique_ptr` - RAII memory management
- `std::shared_ptr` - Shared ownership where needed
- `std::optional` - Optional values
- `std::remove_if` - Algorithm for filtering
- `std::clamp` - Value clamping
- Smart pointers throughout - no manual new/delete

## Technical Details

### Coordinate System
- Center (0, 0) is the defense point
- Radar range: 600 units (configurable)
- Missiles spawn at random positions within range

### Physics
- Missiles move with constant velocity
- Position updated using: `position += velocity * deltaTime`
- Heading angle in degrees, converted to radians for calculations

### Thread Safety
- SimulationConfig uses mutex for thread-safe access
- Qt's signal/slot mechanism handles cross-thread communication

## Future Enhancements

- Missile interception system
- Multiple defense points
- Trajectory prediction
- Historical trail rendering
- Export simulation data
- Save/load scenarios

## License

Educational project - free to use and modify.

## Author

Senior C++ & Qt Developer
