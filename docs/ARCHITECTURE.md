# HyperTerm Architecture

## 1. GUI Layer

Built using Qt 6.

Responsibilities:
- Window management
- Terminal display
- Keyboard input
- GUI event handling

## 2. Terminal Session

Uses Linux PTY interfaces.

Responsibilities:
- Creating a pseudo-terminal
- Launching Bash
- Sending input
- Receiving shell output

## 3. Linux Process Management

Uses Linux/POSIX interfaces.

Important functions:
- forkpty()
- exec()
- waitpid()
- ioctl()
- read()
- write()

## 4. Terminal Emulation

Planned responsibilities:
- ANSI escape-sequence parsing
- Cursor positioning
- Screen buffer management
- Terminal colors and attributes

## 5. Future Architecture

Future versions should separate:
- GUI components
- Terminal session management
- Terminal parser
- Screen buffer
- Process lifecycle management
