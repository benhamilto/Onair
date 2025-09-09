# Onair ESP32 Project

## Overview
This project creates an "On Air" indicator system that automatically detects when you're in a Zoom meeting. A monitoring script runs on your computer and watches for Zoom activity. When it detects an active meeting, it sends a request to an ESP32 server, which can control LEDs, displays, or other indicators to show you're in a meeting.

## Hardware Requirements
- Adafruit ESP32 Feather board
- USB cable for programming and power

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
1. Connect ESP32 Feather via USB
2. Click the arrow (→) icon in PlatformIO toolbar
3. Wait for upload to complete

### Serial Monitor
1. Click the plug icon in PlatformIO toolbar
2. Monitor serial output from your ESP32

## Board Specifications
- **Microcontroller**: ESP32
- **Logic Level**: 3.3V
- **Features**: WiFi, Bluetooth, built-in USB-to-serial converter
- **Programming**: Via USB cable

## Project Structure
```
├── src/          # Main source code
├── lib/          # Project libraries  
├── include/      # Header files
└── platformio.ini # PlatformIO configuration
```