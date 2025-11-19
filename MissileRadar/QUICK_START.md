# Quick Start Guide

## Build and Run in 3 Steps

### Step 1: Extract Files
```bash
unzip MissileTracker.zip -d MissileTracker
cd MissileTracker
```

### Step 2: Build
```bash
mkdir build && cd build
cmake ..
cmake --build .
```

### Step 3: Run
```bash
./MissileTracker
```

## Alternative Build (qmake)
```bash
qmake MissileTracker.pro
make
./MissileTracker
```

## Using Qt Creator
1. Open Qt Creator
2. File → Open File or Project
3. Select CMakeLists.txt
4. Configure with your Qt kit
5. Build and Run (Ctrl+R)

## First Time Usage

1. **Start Simulation** - Click "Start" button
2. **Add Missiles** - Click "Add Missile" to add more
3. **Change Strategy** - Select from dropdown menu
4. **Adjust Speed** - Use slider to change simulation speed

## Need Help?

- Read README.md for full overview
- Check BUILD_INSTRUCTIONS.md for detailed build guide
- See DESIGN_PATTERNS.md to understand the architecture
- Read USAGE_AND_EXTENSIONS.md for examples and extensions

## Requirements

- C++17 compiler (GCC 7+, Clang 5+, MSVC 2017+)
- Qt 6.x or Qt 5.15+
- CMake 3.16+ (or qmake as alternative)

## Project Structure

```
31 files total:
├── Source Code (23 files)
│   ├── Headers (.h): 11 files
│   └── Implementation (.cpp): 11 files
├── Build Files (2 files)
│   ├── CMakeLists.txt
│   └── MissileTracker.pro
├── Documentation (6 files)
│   ├── README.md
│   ├── BUILD_INSTRUCTIONS.md
│   ├── DESIGN_PATTERNS.md
│   ├── USAGE_AND_EXTENSIONS.md
│   ├── PROJECT_SUMMARY.md
│   └── QUICK_START.md (this file)
└── Other (3 files)
    ├── LICENSE
    ├── .gitignore
    └── MissileTracker.zip
```

## Features at a Glance

✓ Visual radar display with rotating sweep
✓ Real-time missile tracking
✓ Multiple tracking strategies (switchable at runtime)
✓ Color-coded threat levels (red/orange/green)
✓ Interactive table with all missile parameters
✓ Adjustable simulation speed (0.1x - 5.0x)
✓ Professional Qt GUI with menus and controls

## Design Patterns Used

1. **Factory Method** - Missile creation
2. **Strategy** - Tracking algorithms
3. **Singleton** - Global configuration
4. **Observer** - GUI updates (Qt signals/slots)
5. **MVC** - Data display in table
6. **RAII** - Automatic resource management

## Troubleshooting

**Qt not found?**
```bash
cmake -DCMAKE_PREFIX_PATH=/path/to/Qt/version/compiler ..
```

**Compile errors?**
- Check C++17 support: `g++ --version` (needs 7+)
- Install Qt development packages

**Need Qt?**
- Ubuntu: `sudo apt install qt6-base-dev`
- macOS: `brew install qt@6`
- Windows: Download from qt.io

## What's Next?

1. Explore the code - Clean, well-documented C++17
2. Read DESIGN_PATTERNS.md - Learn the architecture
3. Try USAGE_AND_EXTENSIONS.md - Add your own features
4. Modify and experiment - It's MIT licensed!

Enjoy exploring professional C++ and Qt development!
