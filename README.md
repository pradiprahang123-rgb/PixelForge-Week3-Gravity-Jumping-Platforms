# PixelForge - Week 3

SkillMe C++ Internship - PixelForge: A Terminal 2D Game

## Week 3: Gravity, Jumping & Platforms
In Week 3, I converted the game into a tick-based loop and added gravity, jumping, and platforms.

## Features
- 10x10 game board
- Player shown as @, platforms and obstacles shown as #, goal shown as G
- A/D to move, W to jump, S to wait, Q to quit
- Jump only works when player is grounded
- Gravity pulls player down to the floor or platform
- 3 mid-air platforms to land on
- Lives system and obstacle collision from Week 2
- Win and Game Over messages

## Tick Rate and Gravity
Tick rate: 150ms using std::this_thread::sleep_for.
Gravity: 1, jump velocity: -2.

I chose 150ms because the game feels steady and responsive, not too fast or frozen. I chose gravity 1 because the player falls clearly one step at a time and jumping feels controlled in the terminal.

## How to Run
Compile and run main.cpp in any C++ compiler or OneCompiler.
