#!/bin/bash

# Function to run build.sh in a specified directory
run_build_script() {
    directory=$1
    echo "Running build.sh in $directory..."

    # Check if the directory exists
    if [ -d "$directory" ]; then
        cd "$directory"
        
        # Run the build.sh scripts
		chmod +x build.sh
        ./build.sh
        if [ $? -ne 0 ]; then
            echo "Error: build.sh failed in $directory"
            exit 1
        fi
        
        # Return to the original directory
        cd - > /dev/null
    else
        echo "Error: Directory $directory does not exist."
        exit 1
    fi
}

# Run the build.sh script in all specified directories
run_build_script "algo_deterministic"
run_build_script "algo_random"
run_build_script "simulator"

echo "All build.sh scripts executed successfully."
