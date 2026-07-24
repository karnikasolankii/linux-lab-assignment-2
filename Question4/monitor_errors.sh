#!/usr/bin/env bash

set -u

LOG_FILE="${1:-app.log}"
REPORT_FILE="${2:-error_report.log}"

if [[ ! -f "$LOG_FILE" ]]; then
    touch "$LOG_FILE"
fi

echo "Monitoring $LOG_FILE"
echo "Press Ctrl+C to stop."

tail -F "$LOG_FILE" 2>/dev/null |
    tee >(grep --line-buffered "ERROR" >> "$REPORT_FILE")