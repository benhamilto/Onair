#!/bin/bash

# Script to check if a Zoom call is ongoing on macOS
# Communicates with nRF52832 OnAir Switch via Bluetooth Low Energy (BLE)
# Returns exit code 0 if call is active, 1 if not active

check_zoom_process() {
    # Check if Zoom is running
    if ! pgrep -f "zoom.us" > /dev/null 2>&1; then
        return 1
    fi
    return 0
}

check_zoom_audio() {
    # Check if Zoom is using audio devices (microphone/camera)
    # This uses lsof to check if Zoom has audio device files open
    local zoom_pids=$(pgrep -f "zoom.us")
    if [ -z "$zoom_pids" ]; then
        return 1
    fi
    
    for pid in $zoom_pids; do
        # Check for audio device usage
        if lsof -p "$pid" 2>/dev/null | grep -E "(coreaudio|AudioUnit)" > /dev/null; then
            return 0
        fi
    done
    return 1
}

check_zoom_network() {
    # Check for multiple active network connections from Zoom (indicating a call)
    local zoom_pids=$(pgrep -f "zoom.us")
    if [ -z "$zoom_pids" ]; then
        return 1
    fi
    
    for pid in $zoom_pids; do
        # Count established connections - calls typically have multiple connections (audio/video)
        local conn_count=$(lsof -i -p "$pid" 2>/dev/null | grep "ESTABLISHED" | wc -l)
        # If there are 3+ established connections, likely in a call
        if [ "$conn_count" -ge 3 ]; then
            return 0
        fi
    done
    return 1
}

check_zoom_window() {
    # Check Zoom window titles for call indicators
    # Uses osascript to get window information
    local window_info=$(osascript -e '
        tell application "System Events"
            try
                set zoomWindows to (every window of application process "zoom.us")
                set windowTitles to ""
                repeat with aWindow in zoomWindows
                    set windowTitles to windowTitles & (name of aWindow) & "\n"
                end repeat
                return windowTitles
            on error
                return ""
            end try
        end tell
    ' 2>/dev/null)
    
    if echo "$window_info" | grep -iE "(meeting|call|zoom meeting)" > /dev/null; then
        return 0
    fi
    return 1
}

trigger_led() {
    local action="$1"
    local script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
    
    # Use Python BLE controller with virtual environment
    "$script_dir/venv/bin/python" "$script_dir/ble_controller.py" "$action" > /dev/null 2>&1
}

main() {
    local call_detected=false
    local detection_method=""
    
    # Method 1: Check if Zoom process is running
    if check_zoom_process; then
        # Method 2: Check for audio device usage (most reliable)
        if check_zoom_audio; then
            call_detected=true
            detection_method="audio"
        # Method 3: Check window titles (more reliable than network)
        elif check_zoom_window; then
            call_detected=true
            detection_method="window"
        # Network detection disabled due to false positives from idle connections
        fi
    fi
    
    if [ "$call_detected" = true ]; then
        echo "Zoom call detected (method: $detection_method) - sending BLE ON command"
        trigger_led "on"
        exit 0
    else
        echo "No Zoom call detected - sending BLE OFF command"
        trigger_led "off"
        exit 1
    fi
}

# Show usage if help requested
if [ "$1" = "-h" ] || [ "$1" = "--help" ]; then
    echo "Usage: $0 [options]"
    echo "Check if a Zoom call is ongoing on macOS"
    echo ""
    echo "Options:"
    echo "  -h, --help    Show this help message"
    echo "  -q, --quiet   Quiet mode (no output)"
    echo ""
    echo "Exit codes:"
    echo "  0 - Zoom call is active"
    echo "  1 - No Zoom call detected"
    exit 0
fi

# Quiet mode
if [ "$1" = "-q" ] || [ "$1" = "--quiet" ]; then
    exec > /dev/null 2>&1
fi

main