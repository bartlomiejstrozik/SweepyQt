# SweepyQt

A Minesweeper game written in C++ using Qt Widgets.

The project is a C++ rewrite of the original
Python/Kivy implementation.

## Current features

- Main menu
- Custom board dimensions (10-50)
- Random mine generation
- Adjacent mine counting
- Keyboard-based player movement
- Player position highlighting
- Graphical cell resources
- Qt Signals and Slots

## Technologies

- C++17
- Qt Widgets
- CMake
- Git

## How to run

1. Clone the repository.
2. Open CMakeLists.txt in Qt Creator.
3. Select a compatible Desktop Qt Kit.
4. Configure the project.
5. Build and run the application.

## Project structure

- mainwindow - Main menu and configuration
- gameboard - Board generation and game mechanics
- cell - Individual cell state and appearance
- images - Graphical resources
- resources.qrc - Qt resource configuration

## Planned features

- Multiplayer support
- Mine flagging
- Cell uncovering
- Scoring system
- Game summary

## Status

Project under development.