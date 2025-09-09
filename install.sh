#!/bin/bash

# OnAir Zoom Monitor Installation Script
# This script installs the Zoom monitoring service on macOS

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
INSTALL_DIR="$HOME/.onair"
LAUNCHAGENTS_DIR="$HOME/Library/LaunchAgents"
PLIST_NAME="com.onair.zoommonitor.plist"

echo "Installing OnAir Zoom Monitor..."

# Create installation directory
echo "Creating installation directory..."
mkdir -p "$INSTALL_DIR"

# Copy script to installation directory
echo "Copying script..."
cp "$SCRIPT_DIR/check_zoom_call.sh" "$INSTALL_DIR/"
chmod +x "$INSTALL_DIR/check_zoom_call.sh"

# Create LaunchAgent plist with correct path
echo "Setting up LaunchAgent..."
sed "s|__SCRIPT_PATH__|$INSTALL_DIR/check_zoom_call.sh|g" "$SCRIPT_DIR/$PLIST_NAME" > "$LAUNCHAGENTS_DIR/$PLIST_NAME"

# Load the LaunchAgent
echo "Loading LaunchAgent..."
launchctl unload "$LAUNCHAGENTS_DIR/$PLIST_NAME" 2>/dev/null || true
launchctl load "$LAUNCHAGENTS_DIR/$PLIST_NAME"

echo ""
echo "✅ Installation complete!"
echo ""
echo "The service will:"
echo "  • Check for Zoom calls every 30 seconds"
echo "  • Turn your OnAir LED on during calls"
echo "  • Turn your OnAir LED off when no calls are active"
echo "  • Start automatically when you log in"
echo ""
echo "Logs are written to:"
echo "  • /tmp/onair-zoom-monitor.log"
echo "  • /tmp/onair-zoom-monitor.error.log"
echo ""
echo "To uninstall, run: ./uninstall.sh"