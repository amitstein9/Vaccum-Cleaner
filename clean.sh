#!/bin/bash

# Delete all files and directories from outputs
echo "Cleaning outputs directory..."
rm -rf ./outputs/*

# Delete all files from input_files/random_input
echo "Cleaning input_files/random_input directory..."
rm -rf ./input_files/random_input/*

# Delete all files from dep directory
echo "Cleaning dep directory..."
rm -rf ./dep/*

# Delete everything from algos_so directory
echo "Cleaning algos_so directory..."
rm -rf ./algos_so/*

# Delete the build directory from every directory that has one
echo "Cleaning all build directories..."
find . -type d -name "build" -exec rm -rf {} +

# Delete myrobot executable from ./simulator
echo "Deleting myrobot executable from simulator directory..."
rm -f ./simulator/myrobot

# Delete summary.csv file
echo "Deleting summary.csv file..."
rm -f ./summary.csv

# Clean error_files directory
echo "Cleaning error_files directory..."
rm -rf ./error_files/*

# Delete all Zone.Identifier files
echo "Deleting Zone.Identifier files..."
find . -type f -name "Zone.Identifier" -exec rm -f {} +

# Delete all .error files from ./simulator
echo "Deleting all .error files from simulator directory..."
find ./simulator -type f -name "*.error" -exec rm -f {} +

echo "Clean up completed."
