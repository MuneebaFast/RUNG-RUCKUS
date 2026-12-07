RUNG RUCKUS
Single-screen console platformer in C++ (Windows). First-semester PF project.
Inspired by Aldo's Adventure (1987) and Donkey Kong.

GOAL
Reach the treasure chest at the top of each of the 3 levels. You have 3 lives.

CONTROLS
Left/Right  run
Up/Down     climb ladders
Space       jump
Esc         back to menu

HAZARDS
moving barrels, fire and disappearing platforms (levels 2-3).
Touching one costs a life.

SCORE
Level clear: 50 / 75 / 100. Coin: 15. Green box: extra life.
300+ points gives the Master Collector trophy.

FILES
RungRuckus.cpp, mygraphics.cpp/.h, myconsole.cpp/.h

BUILD
Visual Studio: add all files to a console project and build.

Run in the classic Windows console, not Windows Terminal.

KNOWN ISSUES
Some flicker . Text limited to 19 characters.