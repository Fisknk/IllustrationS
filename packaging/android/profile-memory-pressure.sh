#!/usr/bin/env bash
set -euo pipefail

APP_ID="${1:-}"
OUTPUT="${2:-illustrations-memory-profile-$(date +%Y%m%d-%H%M%S).txt}"
ADB_BIN="${ADB:-adb}"

if [[ -z "$APP_ID" ]]; then
    echo "Usage: $0 <application-id> [output-file]" >&2
    echo "Release: com.fisknk.illustrations | Debug: com.fisknk.illustrations.debug | Nightly: com.fisknk.illustrations.next" >&2
    exit 2
fi

if ! command -v "$ADB_BIN" >/dev/null 2>&1; then
    echo "adb was not found. Install Android Platform Tools or set ADB to its path." >&2
    exit 1
fi

if ! "$ADB_BIN" get-state >/dev/null 2>&1; then
    echo "No ready Android device or emulator was found by adb." >&2
    exit 1
fi

snapshot() {
    local label="$1"
    echo
    echo "===== $label — $(date --iso-8601=seconds) ====="
    "$ADB_BIN" shell dumpsys meminfo "$APP_ID"
}

send_trim() {
    local level="$1"

    echo
    read -r -p "Press Enter to send $level (keep IllustrationS open), or Ctrl+C to stop: " _
    echo "Sending trim level: $level"
    if "$ADB_BIN" shell am send-trim-memory "$APP_ID" "$level"; then
        sleep 3
        snapshot "After $level"
    else
        echo "The device did not accept synthetic trim level $level; continuing."
    fi
}

{
    echo "IllustrationS Android memory-pressure profile"
    echo "Application ID: $APP_ID"
    echo "Device: $("$ADB_BIN" get-serialno)"
    echo "Started: $(date --iso-8601=seconds)"
    echo
    echo "Keep the same document open throughout the run."
    snapshot "Baseline"
    send_trim "RUNNING_LOW"
    send_trim "RUNNING_CRITICAL"
    send_trim "HIDDEN"
    send_trim "BACKGROUND"
    snapshot "Final"
    echo
    echo "Profile complete. Check that the document still paints, pans, zooms, and undoes correctly."
} | tee "$OUTPUT"

echo
echo "Saved memory snapshots to: $OUTPUT"
