#!/usr/bin/env bash

find "${1:-.}" -type f -size +100M -exec ls -lh {} + 2>/dev/null