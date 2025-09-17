# Project Details

## Hardware
- **Board**: Adafruit Feather nRF52832 (Bluefruit)
- **Development Environment**: PlatformIO

## Development Environment
- **IDE**: VS Code with PlatformIO extension
- **Build/Upload**: Use VS Code PlatformIO tasks (not command line)
- **Monitor**: Use VS Code PlatformIO serial monitor

## Development Commands (Reference Only - Use VS Code)
```bash
# Build the project
pio run

# Upload to device
pio run --target upload

# Monitor serial output
pio device monitor

# Clean build files
pio run --target clean
```

**Note**: Build and upload tasks should be performed using VS Code PlatformIO extension interface, not command line.

## Project Structure
- `src/` - Main source code
- `lib/` - Project libraries
- `platformio.ini` - PlatformIO configuration
- `include/` - Header files

## Notes
- nRF52832 Feather provides Bluetooth Low Energy (BLE) capabilities
- Built-in USB-to-serial converter for easy programming
- 3.3V logic level