# Build Instructions - Missile Tracker System

## Prerequisites

### All Platforms
- C++17 compatible compiler
- Qt 6.x or Qt 5.15+ with Widgets module

### Platform Specific

#### Ubuntu/Debian
```bash
sudo apt update
sudo apt install build-essential cmake
sudo apt install qt6-base-dev qt6-base-dev-tools
# OR for Qt5:
# sudo apt install qtbase5-dev qtbase5-dev-tools
```

#### Fedora/RHEL
```bash
sudo dnf groupinstall "Development Tools"
sudo dnf install cmake
sudo dnf install qt6-qtbase-devel
# OR for Qt5:
# sudo dnf install qt5-qtbase-devel
```

#### macOS
```bash
# Install Xcode Command Line Tools
xcode-select --install

# Install Homebrew if not already installed
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"

# Install Qt
brew install qt@6
# OR for Qt5:
# brew install qt@5
```

#### Windows
1. Install Visual Studio 2019 or later with C++ support
2. Download and install Qt from: https://www.qt.io/download
3. Install CMake from: https://cmake.org/download/

## Building Methods

### Method 1: Using CMake (Recommended)

#### Linux/macOS
```bash
# Navigate to project directory
cd /path/to/MissileTracker

# Create build directory
mkdir build
cd build

# Configure (Qt6)
cmake ..

# OR if CMake cannot find Qt6, specify Qt path:
cmake -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/gcc_64 ..

# For Qt5:
# cmake -DCMAKE_PREFIX_PATH=/path/to/Qt/5.15/gcc_64 ..

# Build
cmake --build . -j4

# Run
./MissileTracker
```

#### Windows with Visual Studio
```bash
# Navigate to project directory
cd C:\path\to\MissileTracker

# Create build directory
mkdir build
cd build

# Configure (specify generator and Qt path)
cmake .. -G "Visual Studio 16 2019" -DCMAKE_PREFIX_PATH=C:\Qt\6.x\msvc2019_64

# Build
cmake --build . --config Release

# Run
Release\MissileTracker.exe
```

### Method 2: Using qmake

#### All Platforms
```bash
# Navigate to project directory
cd /path/to/MissileTracker

# Generate Makefile
qmake MissileTracker.pro

# Build
make

# OR on Windows with MSVC:
# nmake

# Run
./MissileTracker  # Linux/macOS
# OR
# MissileTracker.exe  # Windows
```

### Method 3: Using Qt Creator IDE

1. Open Qt Creator
2. File → Open File or Project
3. Select `CMakeLists.txt` or `MissileTracker.pro`
4. Configure project with your Qt kit
5. Build → Build Project
6. Run → Run (or press Ctrl+R / Cmd+R)

## Troubleshooting

### Qt Not Found
**Problem:** CMake cannot find Qt installation

**Solution:** Specify Qt installation path:
```bash
cmake -DCMAKE_PREFIX_PATH=/path/to/Qt/version/compiler ..
```

Common Qt paths:
- Linux: `/opt/Qt/6.x/gcc_64` or `/usr/lib/x86_64-linux-gnu/cmake/Qt6`
- macOS: `/usr/local/opt/qt@6` or `~/Qt/6.x/clang_64`
- Windows: `C:\Qt\6.x\msvc2019_64`

### C++17 Not Supported
**Problem:** Compiler does not support C++17

**Solution:** Update your compiler:
- GCC: Version 7 or later
- Clang: Version 5 or later
- MSVC: Visual Studio 2017 or later

### Missing Qt Modules
**Problem:** Cannot find Qt Widgets module

**Solution:** Install Qt with Widgets component:
```bash
# Ubuntu/Debian
sudo apt install qt6-base-dev

# Fedora
sudo dnf install qt6-qtbase-devel

# macOS
brew install qt@6
```

### Math Functions Not Found (Linux)
**Problem:** Linking error with math functions (sqrt, cos, sin)

**Solution:** Add math library to linker:
Edit `CMakeLists.txt` and add:
```cmake
target_link_libraries(MissileTracker PRIVATE m)
```

### MOC Errors
**Problem:** Meta Object Compiler (MOC) errors

**Solution:** Ensure:
1. `CMAKE_AUTOMOC` is ON in CMakeLists.txt
2. Qt headers are properly included
3. Q_OBJECT macro is present in class declarations
4. Clean and rebuild: `rm -rf build && mkdir build && cd build && cmake .. && make`

## Verification

After successful build, verify installation:

```bash
# Check executable exists
ls -lh MissileTracker  # Linux/macOS
# OR
dir MissileTracker.exe  # Windows

# Run application
./MissileTracker  # Linux/macOS
# OR
MissileTracker.exe  # Windows
```

The application should start with:
- Main window showing radar display
- Control panel on the right
- 5 initial missiles on radar
- Menu bar with File, View, Simulation menus

## Clean Build

If you encounter issues, try a clean build:

```bash
# Remove build directory
rm -rf build

# Start fresh
mkdir build
cd build
cmake ..
cmake --build .
```

## Additional Notes

### Debug Build
For debugging, use Debug configuration:
```bash
cmake -DCMAKE_BUILD_TYPE=Debug ..
cmake --build .
```

### Release Build
For optimized release build:
```bash
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build .
```

### Parallel Build
Speed up compilation with parallel jobs:
```bash
cmake --build . -j$(nproc)  # Linux/macOS
# OR
cmake --build . -j%NUMBER_OF_PROCESSORS%  # Windows
```

## Support

If you continue to have issues:
1. Verify Qt installation with: `qmake --version`
2. Check CMake version: `cmake --version` (should be 3.16+)
3. Confirm compiler version supports C++17
4. Review CMake output for specific error messages
