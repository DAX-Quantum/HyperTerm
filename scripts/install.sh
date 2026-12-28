#!/bin/bash

set -eu

PROJECT_DIR="$(cd "$(dirname "$0")/.." && pwd)"

BINARY="$PROJECT_DIR/build/hyperterm-gui"

INSTALL_DIR="$HOME/.local/bin"

DESKTOP_DIR="$HOME/.local/share/applications"

if [ ! -x "$BINARY" ]; then
    echo "Error: HyperTerm executable not found."
    echo "Build the project first."
    exit 1
fi

mkdir -p "$INSTALL_DIR"
mkdir -p "$DESKTOP_DIR"

# Install executable
cp "$BINARY" "$INSTALL_DIR/hyperterm-gui"

chmod +x "$INSTALL_DIR/hyperterm-gui"

# Create GNOME application launcher
cat > "$DESKTOP_DIR/hyperterm.desktop" <<EOF
[Desktop Entry]
Name=HyperTerm
Comment=Custom Linux Terminal Emulator
Exec=$INSTALL_DIR/hyperterm-gui
Terminal=false
Type=Application
Categories=System;TerminalEmulator;
EOF

chmod 644 "$DESKTOP_DIR/hyperterm.desktop"

echo "HyperTerm installed successfully!"
echo "Executable: $INSTALL_DIR/hyperterm-gui"
echo "Launcher: $DESKTOP_DIR/hyperterm.desktop"
