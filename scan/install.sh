#!/bin/bash
set -eu

./build.sh

PROGRAM="arply"

echo "Installing program to /usr/local/bin/"

sudo install -D -m 0755 "bin/$PROGRAM" "/usr/local/bin/$PROGRAM"

echo "Program successfully installed"
echo "To uninstall $PROGRAM run: sudo rm /usr/local/bin/$PROGRAM"
echo "You can now remove this script"
