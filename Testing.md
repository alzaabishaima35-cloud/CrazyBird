
# Crazy Bird Challenge – Project Report

Course: Programming II  
Project: Semester Project 2  
Student ID: KH2510432  
Team Status: Individual work, approved by the instructor.

## 1. Project Overview

Crazy Bird Challenge is a slingshot game developed using C++ and Raylib. The player has three attempts to destroy three targets.

## 2. Class Design

| Class | Responsibility |
|---|---|
| GameObject | Abstract parent class |
| Bird | Position, velocity and movement |
| Block | Breakable obstacles |
| Target | Objects required to win |
| Slingshot | Aiming and launching |
| Level | Collision detection and object management |
| Game | Score, attempts and game states |
| GameConfig | Game settings |

## 3. OOP Principles

- Encapsulation: Private variables protect position, velocity and active state.
- Inheritance: Bird, Block and Target inherit from GameObject.
- Abstraction: GameObject contains a pure virtual Draw function.
- Polymorphism: Derived objects are drawn through GameObject pointers.

## 4. Memory Management

Level owns dynamically allocated blocks and targets. Objects are created using new and released using delete. A virtual destructor supports safe deletion through base-class pointers. Restart resets existing objects.

## 5. Innovative Extension

Stage 2 introduces a Speed Boost ability.

Pressing SPACE during flight multiplies the bird's velocity by 1.5. The ability can only be activated once per launch.

This feature allows the player to change the flight path and reach targets using different strategies.

The Bird class handles the boost, while the Game class handles keyboard input.

## 6. AI Usage

Example 1:
- Tool: ChatGPT.
- Assistance: Core game code and OOP design.
- Verification: Compiled and played Stage 1 on macOS. Achieved a winning score of 300.

Example 2:
- Tool: ChatGPT.
- Assistance: Speed Boost implementation.
- Verification: Compiled Stage 2 and observed increased bird speed during flight.

## 7. Collaboration and Version Control

The project was developed individually with instructor approval.

Repository link:
https://github.com/alzaabishaima35-cloud/CrazyBird

Stage 1 commit: ab6f656
Stage 2 commit: 1af5546
Makefile correction: 84b64af

Initial integration checkpoint: Not recorded.

## 8. Testing and Debugging

Both stages compiled and ran on macOS with Raylib 6.2.

All planned tests were completed successfully.

- Slingshot launching: Pass.
- Collision detection: Pass.
- Block and target destruction: Pass.
- Scoring: Pass.
- Win and lose conditions: Pass.
- Pause and resume: Pass.
- Restart: Pass.
- Speed Boost: Pass.
- Boost limited to once per launch: Pass.
- SPACE during pause: Pass.
- Boost reset on the next launch: Pass.

A Makefile error was identified and corrected. Both stages were tested successfully.

## 9. Conclusion

The project demonstrates C++ object-oriented programming, dynamic memory management, collision detection, gravity and an interactive gameplay extension.

The project was completed individually with instructor approval, and all planned gameplay tests passed.
