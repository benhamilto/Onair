#!/bin/bash

# OnAir Zoom Monitor Uninstallation Script

INSTALL_DIR="$HOME/.onair"
LAUNCHAGENTS_DIR="$HOME/Library/LaunchAgents"
PLIST_NAME="com.onair.zoommonitor.plist"

echo "Uninstalling OnAir Zoom Monitor..."

# Unload and remove LaunchAgent
if [ -f "$LAUNCHAGENTS_DIR/$PLIST_NAME" ]; then
    echo "Removing LaunchAgent..."
    launchctl unload "$LAUNCHAGENTS_DIR/$PLIST_NAME" 2>/dev/null || true
    rm "$LAUNCHAGENTS_DIR/$PLIST_NAME"
fi

# Remove installation directory
if [ -d "$INSTALL_DIR" ]; then
    echo "Removing installation files..."
    rm -rf "$INSTALL_DIR"
fi

# Clean up log files
echo "Cleaning up log files..."
rm -f /tmp/onair-zoom-monitor.log
rm -f /tmp/onair-zoom-monitor.error.log

echo "✅ Uninstallation complete!"