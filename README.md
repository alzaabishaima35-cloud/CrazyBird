# Crazy Bird Challenge

Programming II – Semester Project 2

## Project Description
Crazy Bird Challenge is a slingshot game developed using C++ and Raylib. The player launches a bird to destroy targets using three attempts.

## Stage 1
- Slingshot aiming and launching.
- Gravity and collision detection.
- Five blocks and three targets.
- Scoring, attempts, win and lose conditions.
- Pause and restart.

## Stage 2
A Speed Boost ability increases the bird's velocity by 50% when SPACE is pressed during flight. The ability can be used once per launch.

## Controls
- ENTER: Start game.
- Mouse: Drag and release the bird.
- SPACE: Speed Boost (Stage 2).
- P: Pause or resume.
- R: Restart.
- ESC: Exit.

## Build and Run
Requirements: C++17, Raylib and Homebrew on macOS.

Build: `make`

Run Stage 1: `./Stage1`

Run Stage 2: `./Stage2`

## Configuration
GameConfig stores gravity, launch strength, maximum pull distance, bird radius, attempts and shot timeout.

## Credits
Raylib graphics library.
ChatGPT assisted with code generation and feature implementation.

## Known Issues
Full edge-case testing is pending. Individual project approval and teamwork requirements are pending.