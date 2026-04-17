# Dormitory Management System

## Prerequisites

### Build Dependencies
- CMake (3.14+)
- Qt6 (Core, Qml, Quick, Gui, Widgets)
- C++ Compiler (g++ or clang)

### Runtime Dependencies (Linux/Debian/Ubuntu)
You must install these packages to run the application:
```bash
sudo apt-get install build-essential cmake qt6-base-dev qt6-declarative-dev qml6-module-qtquick qml6-module-qtquick-window qml6-module-qtquick-controls qml6-module-qtquick-layouts qml6-module-qtquick-templates qml6-module-qtqml-workerscript qml6-module-qtqml qt6-wayland
```

If you encounter `qt.qpa.plugin` errors, try running with:
```bash
QT_QPA_PLATFORM=xcb ./DormManager
``` (GCC/Clang)
- CMake 3.16+
- Qt 6 (Core, Quick, QML)

## Build Instructions

1. Install dependencies (Ubuntu/Debian):
   ```bash
   sudo apt update
   sudo apt install build-essential cmake qt6-base-dev qt6-declarative-dev glslang-tools
   ```

2. Build the project:
   ```bash
   mkdir build
   cd build
   cmake ..
   make
   ```

3. Run the application:
   ```bash
   ./DormManager
   ```
