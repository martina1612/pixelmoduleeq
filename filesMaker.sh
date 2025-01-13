#!/bin/bash

# Directory to search
TARGET_DIR="/home/sravera/dEdxEqualization/data16"

# Check if the directory exists
if [ ! -d "$TARGET_DIR" ]; then
    echo "Error: Directory $TARGET_DIR does not exist."
    exit 1
fi

# List directories inside the target directory
# Run the file maker file on each dataset
cd pixelmoduleeq/fileMaker/

for entry in "$TARGET_DIR"/*; do
    if [ -d "$entry" ]; then
	./fileMaker "$entry"
    fi
done

cd /home/sravera/dEdxEqualization

