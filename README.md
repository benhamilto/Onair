# Onair NRF52 Project

## Overview
This project creates an "On Air" indicator system that automatically detects when you're in a Zoom meeting. A monitoring script runs on your computer and watches for Zoom activity. When it detects an active meeting, it communicates via Bluetooth Low Energy (BLE) with an nRF52832 device, which can control LEDs, displays, or other indicators to show you're in a meeting.

## Hardware Requirements
- Adafruit Feather nRF52832 board (Bluefruit)
- USB cable for programming and power

## BLE Communication
The system uses Bluetooth Low Energy for wireless communication between your computer and the nRF52832 device:

- **Device Name**: OnairSwitch
- **Service UUID**: 12345678-1234-5678-1234-56789ABCDEF0  
- **Characteristic UUID**: 12345678-1234-5678-1234-56789ABCDEF1
- **Commands**: `on`, `off`, `status`

### Python BLE Controller
The project includes a Python script (`ble_controller.py`) that handles BLE communication:

```bash
# Setup virtual environment (first time only)
python3 -m venv venv
source venv/bin/activate
pip install -r requirements.txt

# Manual control examples
./venv/bin/python ble_controller.py on      # Turn on
./venv/bin/python ble_controller.py off     # Turn off  
./venv/bin/python ble_controller.py status  # Get status
```

## Software Installation

### macOS Installation
1. Run the installation script:
   ```bash
   ./install.sh
   ```

### Manual Installation (All Platforms)

#### 1. Install VS Code
Download and install [Visual Studio Code](https://code.visualstudio.com/)

#### 2. Install PlatformIO Extension
1. Open VS Code
2. Go to Extensions (Ctrl+Shift+X)
3. Search for "PlatformIO IDE"
4. Install the official PlatformIO extension

#### 3. Open Project
1. Open VS Code
2. File → Open Folder
3. Select this project directory

## Development Workflow

### Building the Project
1. Open VS Code with this project
2. Use PlatformIO toolbar at bottom of VS Code
3. Click the checkmark (✓) icon to build

### Uploading to Device
1. Connect Adafruit Feather nRF52832 via USB
2. Click the arrow (→) icon in PlatformIO toolbar
3. Wait for upload to complete

### Serial Monitor
1. Click the plug icon in PlatformIO toolbar
2. Monitor serial output from your nRF52832

## Board Specifications
- **Microcontroller**: nRF52832
- **Logic Level**: 3.3V
- **Features**: Bluetooth Low Energy (BLE), built-in USB-to-serial converter
- **Programming**: Via USB cable

## Project Structure
```
├── src/          # Main source code
├── lib/          # Project libraries  
├── include/      # Header files
└── platformio.ini # PlatformIO configuration
```