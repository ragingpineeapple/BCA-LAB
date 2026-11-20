#!/bin/bash

echo "=== OS Health Report ==="
echo "Date: $(date)"
echo "Host: $(hostname)"

echo ""
echo "--- CPU & Load ---"
top -bn1 | grep "Cpu(s)" | awk '{print "CPU Usage: " 100 - $8 "%"}'
uptime

echo ""
echo "--- Memory ---"
free -h

echo ""
echo "--- Disk ---"
df -h