#!/bin/bash

if [ $# -eq 0 ]; then
    echo "Usage: $0 <filename>"
    exit 1
fi

filename="$1"

if [ ! -e "$filename" ]; then
    echo "Error: File '$filename' does not exist."
    exit 1
fi

echo " File Metadata for: $filename"

echo "Permissions   : $(stat -c "%A (%a)" "$filename")"
echo "File Size     : $(stat -c "%s" "$filename") bytes"
echo "Last Modified : $(stat -c "%y" "$filename")"

