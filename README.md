# The Last Train - Programming Fundamentals Project (Procedural / No Structs)

CS-1002: Programming Fundamentals (AI & DS)

## Architecture Overview
This project strictly follows primitive procedural programming concepts:
- **No Structs / No OOP**: All variables, game statuses, inventory, and building rooms are stored in primitive types (`int`, `char`, `bool`) and multi-dimensional parallel arrays.
- `include/`: Modular C++ header definitions (`config.h`, `state.h`, `level.h`, `simulator.h`, `physics.h`, `switches.h`, `logger.h`, `util.h`, `viewer_iface.h`).
- `src/core/`: Modular implementation files.
- `data/`: Building map (`building.txt`) and configuration (`initial-state.txt`).
- `out/`: Runtime save states (`savegame.txt`) and session summary reports (`game_summary.txt`).
- `docs/`: Blueprint diagrams (`Project_Diagram.jpg`) and documentation.

Module	Responsibility	Written by
util	Helpers: clampInt, stringEquals, trimWhitespace, isSpaceChar, printHeader, clearScreen	Aysha Zia
level	loadBuildingMap, loadInitialState, validateStartingRoom, getEntityName	Aysha Zia
physics	Room connectivity and movement rules, resource clamping, inventory handling	Shafaq Naveed
switches	Puzzle and access rules (lifts, locked door, fuse, cabinet code)	Shafaq Naveed
simulator	Game loop and the command handlers (move, inspect, collect, use)	Shafaq Naveed
logger	saveGameStateToFile, loadGameStateFromFile, writeGameSummaryReport	Aysha Zia
viewer_iface_core	Console display: dashboard, room details, building map, objectives checklist	Aysha Zia
Team contributions
Member	Roll No	Files
Aysha Zia	26i-2520	util.cpp, level.cpp, logger.cpp, viewer_iface_core.cpp
Shafaq Naveed	26i-2518	simulator.cpp, physics.cpp, switches.cpp
3. Build

Requirements: g++ with C++17 support.

bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train

The project compiles without warnings with these flags.

Optional, using CMake:

bash
cmake -S . -B build
cmake --build build
4. Run

Run the program from the project root so the relative paths (./data/..., ./out/...) resolve:

bash
./last_train

On Windows (MinGW or similar): last_train.exe.

Commands

At the first prompt, type a starting room as floor room (for example 4 2), or type load to continue the saved game. After that, type one of these commands at the Command prompt:

Command	Example	What it does
move <floor> <room>	move 2 1	Go to a directly connected room (door, window, stairs or lift)
inspect	inspect	Search the room, list its items and discover clue digits
collect <symbol>	collect <	Pick up an item from the room
use <symbol>	use *	Use an item (* fuse, % medical kit, @ cat carrier, ^ train key)
unlock <code>	unlock 123	Enter the 3-digit code on the cabinet in F5-R1
map	map	Show the building map
goals	goals	Show the objectives checklist
save	save	Save the game to out/savegame.txt
load	load	Load the game from out/savegame.txt
help	help	Show the command list
quit	quit	Save the game and leave (no final report)

Item and symbol names are typed exactly as shown (one character). A command that is invalid or refused (unknown command, wall, locked door, missing item, full backpack) prints a message and costs no Energy and no Time.

5. Game rules summary

Connections between rooms

Symbol	Meaning
D	Ordinary door
W	Window (costs more)
L	Locked door, needs the Master Key
#	Solid wall, impassable
Stairs	F1-R1 ↔ F2-R1, F2-R1 ↔ F3-R1, F4-R1 ↔ F5-R1
Lift 1	Floors 1 and 2, unconditional
Lift 2	F2-R4, F4-R4, F5-R4. Needs the fuse installed and the Lift Pass, or up to 3 trips with the Emergency Access Card

Resources (Energy and Time are clamped between 0 and 100; invalid actions cost nothing)

Action	Energy	Time
Door or stairs	-2	-1
Window	-3	-2
Lift	-4	-3
Inspect, pick up, use	-1	-1
Energy pack	+25	0
Emergency toolkit	+15	0
Observation token	0	+15

If Energy or Time reaches 0 before completion, the mission fails immediately.

Scoring (520 maximum): Master Key 10, clue digits 30, cabinet unlocked 30, Train Key 10, passenger rescued 100, cat secured 100, fuse installed 20, Lift Pass 20, train prepared and boarded 100, victory bonus 100.

6. Data files
data/building.txt (read only)

An ASCII drawing of 16 lines. loadBuildingMap reads it by fixed position:

floor f has its room-names row at line 2 + (5 - f) * 3 and its items row on the next line,
room r (0 to 3) occupies columns starting at 9 + r * 12,
the connectors between rooms are at columns 20, 32 and 44 of the names row.

The result is stored in horizontalConn[5][3], roomEntities[5][4][5] and entityCounts[5][4].

data/initial-state.txt

Lines of the form KEY: value. The loader uses INITIAL_ENERGY, INITIAL_TIME, INITIAL_SCORE and the objective flags (PASSENGER_RESCUED, CAT_RESCUED, CABINET_UNLOCKED, TRAIN_KEY_COLLECTED, FUSE_INSTALLED, LIFT_PASS_COLLECTED, TRAIN_PREPARED), each set to YES or not. Other keys are ignored.

out/savegame.txt

Written in this fixed order:

floor room
energy time score
emergency trips left
inventory count
inventory items, space-separated
the 16 objective flags as 0 or 1
20 lines (floor 1 to 5, room 1 to 4), each: item count followed by the item symbols

On load, the inventory count must be 0 to 10 and each room count 0 to 5, and the file must still be readable at the end. Otherwise loading returns false.

out/game_summary.txt

Written at the end of a game (victory or defeat):

===== GAME SUMMARY =====
Result:VICTORY (or DEFEAT)
Score: ...
Remaining Energy: ...
Remaining Time: ...
Objectives:
  Objective 1: Completed / Not completed
  ... (16 objectives)
Completed N of 16

The 16 objectives, in order: Master Key, Clue 4, Clue 2, Clue 7, Cabinet Unlocked, Train Key, Fuse Collected, Fuse Installed, Lift Pass, Lift 2 Active, Passenger Rescued, Cat Carrier, Cat Secured, Train Prepared, Mission Won, Mission Failed.

7. Design and memory safety
Only primitive types and fixed-size arrays are used (int, char, bool, multi-dimensional parallel arrays). No structs and no classes.
Fixed-size arrays mean there is no dynamic allocation in the modules listed above, so there is nothing to leak.
Pointer arguments are checked for NULL before use, and room and floor numbers are range-checked before they index an array.
File opens are checked, and a missing file makes the loader return false instead of crashing.
Relative paths only (./data/building.txt, ./out/game_summary.txt).
8. Verifying determinism

Run the same command sequence twice from the same initial state and compare the output files. The file data/test_win.txt plays a complete game (starting room 4 2) and contains one save command, so both savegame.txt and game_summary.txt are written.

bash
# Run 1
./last_train < data/test_win.txt > out/run1_console.txt
cp out/savegame.txt out/run1_save.txt
cp out/game_summary.txt out/run1_summary.txt

# Run 2 (same input, same initial state)
./last_train < data/test_win.txt > out/run2_console.txt

# Compare: no output from diff means the files are identical
diff out/run1_console.txt out/run2_console.txt
diff out/run1_save.txt out/savegame.txt
diff out/run1_summary.txt out/game_summary.txt

On Windows, use fc instead of diff.

Identical results are expected because the game uses no random numbers and no clock, and always writes its files in the same fixed order.

9. Assumptions and limitations
building.txt must keep its current layout (16 lines, same column positions), because the parser reads fixed positions.
validateStartingRoom checks that the floor and room are in range and that the room has at least one connector that is not a wall or empty.
The stairs, the lifts and the cabinet code (427) are fixed in the code. They are not read from building.txt.
move goes through one link at a time and does no path search. A wrong cabinet code costs nothing, so tries are unlimited once all clues are found.
With the starting Energy 100 and Time 50, an automated search of the game rules found that the mission can be completed only from some starting rooms (F4-R1, F4-R2 and F5-R1 to F5-R4). From the other rooms the Time runs out first.
10. Sample run

A completed sample run is committed in out/ (savegame.txt and game_summary.txt). It was produced with ./last_train < data/test_win.txt.
