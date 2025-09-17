#!/usr/bin/env python3
"""
BLE Controller for nRF52832 OnAir Switch
Communicates with the nRF52832 device via Bluetooth Low Energy
"""

import asyncio
import sys
import argparse
from bleak import BleakClient, BleakScanner
import logging

# Device configuration matching your nRF52832 code
DEVICE_NAME = "Onair"
UART_SERVICE_UUID = "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
UART_TX_CHAR_UUID = "6E400002-B5A3-F393-E0A9-E50E24DCCA9E" # For sending commands to the device
UART_RX_CHAR_UUID = "6E400003-B5A3-F393-E0A9-E50E24DCCA9E" # For receiving notifications from the device

# Timeout for operations
SCAN_TIMEOUT = 5.0
CONNECT_TIMEOUT = 10.0

class BLEController:
    def __init__(self):
        self.device_address = None
        self.client = None
        
    async def find_device(self):
        """Scan for the OnAir Switch device"""
        print(f"Scanning for device '{DEVICE_NAME}'...")
        
        devices = await BleakScanner.discover(timeout=SCAN_TIMEOUT)
        
        for device in devices:
            if device.name == DEVICE_NAME:
                self.device_address = device.address
                print(f"Found device: {device.name} ({device.address})")
                return True
                
        print(f"Device '{DEVICE_NAME}' not found")
        return False
    
    async def connect(self):
        """Connect to the BLE device"""
        if not self.device_address:
            if not await self.find_device():
                return False
                
        print(f"Connecting to {self.device_address}...")
        
        try:
            self.client = BleakClient(self.device_address, timeout=CONNECT_TIMEOUT)
            await self.client.connect()
            
            if self.client.is_connected:
                print("Connected successfully")
                return True
            else:
                print("Failed to connect")
                return False
                
        except Exception as e:
            print(f"Connection error: {e}")
            return False
    
    async def enable_notifications(self):
        """Enable notifications for the characteristic"""
        try:
            await self.client.start_notify(UART_RX_CHAR_UUID, self.notification_handler)
            print("Notifications enabled on RX characteristic")
        except Exception as e:
            print(f"Could not enable notifications: {e}")
    
    def notification_handler(self, sender, data):
        """Handle notifications from the device"""
        try:
            message = data.decode('utf-8').strip()
            print(f"Notification from device: {message}")
        except Exception as e:
            print(f"Could not decode notification: {e}")
    
    async def disconnect(self):
        """Disconnect from the BLE device"""
        if self.client and self.client.is_connected:
            try:
                # Stop notifications before disconnecting
                await self.client.stop_notify(UART_RX_CHAR_UUID)
            except Exception as e:
                print(f"Could not stop notifications: {e}")
            
            await self.client.disconnect()
            print("Disconnected")
    
    async def send_command(self, command):
        """Send a command to the device"""
        if not self.client or not self.client.is_connected:
            print("Not connected to device")
            return False
            
        try:
            # The command should be a single byte ('0' or '1')
            byte_to_send = command.encode('utf-8')
            await self.client.write_gatt_char(UART_TX_CHAR_UUID, byte_to_send)
            print(f"Sent command: {command}")
            return True
        except Exception as e:
            print(f"Failed to send command: {e}")
            return False

async def main():
    parser = argparse.ArgumentParser(description="BLE controller for OnAir switch")
    parser.add_argument("command", choices=['on', 'off'], help="Command to send ('on' or 'off')")
    args = parser.parse_args()

    controller = BLEController()
    
    try:
        if await controller.connect():
            command_to_send = '1' if args.command == 'on' else '0'
            await controller.send_command(command_to_send)
            # Wait a bit for any notifications if needed
            await asyncio.sleep(1)
    finally:
        await controller.disconnect()

if __name__ == "__main__":
    logging.basicConfig(level=logging.INFO)
    asyncio.run(main())
