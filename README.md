# HyperTerm

A custom Linux terminal emulator built using C++17, Qt 6 and Linux PTY interfaces.

## Overview

HyperTerm is a learning-driven terminal emulator project designed
to explore Linux process management, pseudo-terminals, terminal
interfaces and GUI development.

## Technologies

- C++17
- Qt 6
- Linux
- POSIX system calls
- PTY (Pseudo-Terminal)
- Bash

## Features

- Qt-based graphical interface
- Bash shell integration through forkpty()
- PTY-based command execution
- Basic command history
- Terminal window resizing
- User-local installation scripts

## Project Structure

```text
hyperterm-restart/
├── src/
├── build/
├── docs/
├── scripts/
├── hyperterm.pro
└── README.md
```

## Requirements

- Linux operating system
- C++ compiler
- Qt 6 development libraries
- qmake6
- make
- libutil development library, where required

## Build Instructions

Clone the repository:

```bash
git clone YOUR_REPOSITORY_URL
cd hyperterm-restart
```

Generate the Makefile:

```bash
qmake6 -o build/Makefile hyperterm.pro
```

Compile:

```bash
make -C build
```

Run:

```bash
./build/hyperterm-gui
```

## Installation

```bash
chmod +x scripts/install.sh
./scripts/install.sh
```

## Current Limitations

HyperTerm is an early development project.

- Full VT/xterm terminal emulation is not implemented.
- Interactive terminal applications need further work.
- ANSI escape-sequence rendering is incomplete.
- Robust process lifecycle management needs improvement.
- Multiple terminal tabs are not implemented.

## Future Development

- Complete ANSI/VT parser
- Proper terminal screen buffer
- Interactive keyboard input
- Multiple terminal sessions
- Tabs and panes
- Improved terminal rendering
- RPM packaging

## License

MIT License.
