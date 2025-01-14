#!/bin/bash

# Directory to search                                                                              
TARGET_DIR="/home/sravera/dEdxEqualization/data18_reprocess/"

# Check if the directory exists                                                                    
if [ ! -d "$TARGET_DIR" ]; then
    echo "Error: Directory $TARGET_DIR does not exist."
    exit 1
fi

# Count total number of directories inside the target directory                                    
TOTAL_DIRS=$(find "$TARGET_DIR" -mindepth 1 -maxdepth 1 -type d | wc -l)

# Check if there are any directories to process                                                   
if [ "$TOTAL_DIRS" -eq 0 ]; then
    echo "No directories found in $TARGET_DIR."
    exit 0
fi

# Navigate to the fileMaker directory                                                             
cd fileMaker/ || exit 1

# Initialize counter                                                                               
COUNT=0

# Process each directory                                                                          
for entry in "$TARGET_DIR"/*; do
    if [ -d "$entry" ]; then
	echo "************************************************************"
	echo " Processing " $entry 
	echo "************************************************************"
        ./fileMaker "$entry" # Process the directory
        COUNT=$((COUNT + 1)) # Increment the counter
        PERCENT=$((COUNT * 100 / TOTAL_DIRS)) # Calculate the percentage
	echo "************************************************************"
        echo "Processed $COUNT of $TOTAL_DIRS datasets ($PERCENT%)."
	echo "************************************************************"
    fi
done

