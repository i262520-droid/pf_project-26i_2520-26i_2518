# The Last Train: CS-1002 Programming Fundamentals Project

**Course:** CS-1002 Programming Fundamentals (AI & DS)
**Team:** Aysha Zia (26i-2520), Shafaq Naveed (26i-2518)
**Release tag:** `v1.0.26i-2520`
**Repository:** https://github.com/i262520-droid/pf_project-26i_2520-26i_2518

## 1. About the project

The Last Train is a deterministic, text-based rescue game written in C++ with no classes and no structs. The player explores a 5-floor building with 4 rooms per floor (20 rooms). The goals are to:

- rescue the injured passenger and the stranded cat,
- find the clue digits (4, 2, 7) and open the cabinet to get the Train Key,
- restore Lift 2 by installing the fuse and collecting the Lift Pass,
- prepare and board the train before Energy or Time reaches 0.

Given the same initial state and the same sequence of commands, the game always produces the same resources, states and output files.

This project strictly follows primitive procedural programming concepts: no structs and no classes. All variables, game statuses, inventory, and building rooms are stored in primitive types (`int`, `char`, `bool`) and multi-dimensional parallel arrays.

## 2. Project structure

```
include/      config.h, state.h, level.h, simulator.h, physics.h,
              switches.h, logger.h, util.h, viewer_iface.h
src/core/     main_core.cpp, level.cpp, simulator.cpp, physics.cpp,
              switches.cpp, logger.cpp, util.cpp, viewer_iface_core.cpp
data/         building.txt, initial-state.txt, test_win.txt, test_defeat.txt
out/          savegame.txt, game_summary.txt (sample completed run)
docs/         Project_Diagram.jpg, Flowchart.png, ConsoleUI.png
```

| Module | Responsibility | Written by |
|---|---|---|
| `util` | Helpers: `clampInt`, `stringEquals`, `trimWhitespace`, `isSpaceChar`, `printHeader`, `clearScreen` | Aysha Zia |
| `level` | `loadBuildingMap`, `loadInitialState`, `validateStartingRoom`, `getEntityName` | Aysha Zia |
| `physics` | Room connectivity and movement rules, resource clamping, inventory handling | Shafaq Naveed |
| `switches` | Puzzle and access rules (lifts, locked door, fuse, cabinet code) | Shafaq Naveed |
| `simulator` | Game loop and the command handlers (move, inspect, collect, use) | Shafaq Naveed |
| `logger` | `saveGameStateToFile`, `loadGameStateFromFile`, `writeGameSummaryReport` | Aysha Zia |
| `viewer_iface_core` | Console display: dashboard, room details, building map, objectives checklist | Aysha Zia |

### Team contributions

| Member | Roll No | Files |
|---|---|---|
| Aysha Zia | 26i-2520 | `util.cpp`, `level.cpp`, `logger.cpp`, `viewer_iface_core.cpp` |
| Shafaq Naveed | 26i-2518 | `simulator.cpp`, `physics.cpp`, `switches.cpp` |

## 3. Build

Requirements: `g++` with C++17 support.

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
```

The project compiles without warnings with these flags.

## 4. Run

Run the program from the project root so the relative paths (`./data/...`, `./out/...`) resolve:

```bash
./last_train
```

On Windows (MinGW or similar): `last_train.exe`.

### Commands

The game reads one command per line (the first thing it asks for is the starting room, typed as `floor room`, for example `1 1`, or `load` to continue a saved game).

| Command | What it does | Example |
|---|---|---|
| `move <floor> <room>` | Go to a connected room | `move 2 1` |
| `inspect` | Search the room and show what is in it | `inspect` |
| `collect <item>` | Pick up an item by its symbol | `collect <` |
| `use <item>` | Use an item you are carrying | `use *` |
| `unlock <code>` | Open the cabinet with the 3-digit code | `unlock 427` |
| `map` | Show the building map | `map` |
| `goals` | Show the objectives checklist | `goals` |
| `save` / `load` | Save or load the game | `save` |
| `help` | Show the command list | `help` |
| `quit` | Save the game and leave | `quit` |

An unknown or invalid command prints a message and costs no Energy or Time.

## 5. Game rules summary

**Connections between rooms**

| Symbol | Meaning |
|---|---|
| `D` | Ordinary door |
| `W` | Window (costs more) |
| `L` | Locked door, needs the Master Key |
| `#` | Solid wall, impassable |
| Stairs | F1-R1 ↔ F2-R1, F2-R1 ↔ F3-R1, F4-R1 ↔ F5-R1 |
| Lift 1 | Floors 1 and 2, unconditional |
| Lift 2 | F2-R4, F4-R4, F5-R4. Needs the fuse installed and the Lift Pass, or up to 3 trips with the Emergency Access Card |

**Resources** (Energy and Time are clamped between 0 and 100; invalid actions cost nothing)

| Action | Energy | Time |
|---|---|---|
| Door or stairs | -2 | -1 |
| Window | -3 | -2 |
| Lift | -4 | -3 |
| Inspect, pick up, use | -1 | -1 |
| Energy pack | +25 | 0 |
| Emergency toolkit | +15 | 0 |
| Observation token | 0 | +15 |

If Energy or Time reaches 0 before completion, the mission fails immediately.

**Scoring (520 maximum):** Master Key 10, clue digits 30, cabinet unlocked 30, Train Key 10, passenger rescued 100, cat secured 100, fuse installed 20, Lift Pass 20, train prepared and boarded 100, victory bonus 100.

## 6. Data files

### `data/building.txt` (read only)

An ASCII drawing of 16 lines. `loadBuildingMap` reads it by fixed position:

- floor `f` has its room-names row at line `2 + (5 - f) * 3` and its items row on the next line,
- room `r` (0 to 3) occupies columns starting at `9 + r * 12`,
- the connectors between rooms are at columns 20, 32 and 44 of the names row.

The result is stored in `horizontalConn[5][3]`, `roomEntities[5][4][5]` and `entityCounts[5][4]`.

### `data/initial-state.txt`

Lines of the form `KEY: value`. The loader uses `INITIAL_ENERGY`, `INITIAL_TIME`, `INITIAL_SCORE` and the objective flags (`PASSENGER_RESCUED`, `CAT_RESCUED`, `CABINET_UNLOCKED`, `TRAIN_KEY_COLLECTED`, `FUSE_INSTALLED`, `LIFT_PASS_COLLECTED`, `TRAIN_PREPARED`), each set to `YES` or not. Other keys are ignored.

### `out/savegame.txt`

Written in this fixed order:

1. `floor room`
2. `energy time score`
3. emergency trips left
4. inventory count
5. inventory items, space-separated
6. the 16 objective flags as `0` or `1`
7. 20 lines (floor 1 to 5, room 1 to 4), each: item count followed by the item symbols

On load, the inventory count must be 0 to 10 and each room count 0 to 5, and the file must still be readable at the end. Otherwise loading returns false.

### `out/game_summary.txt`

Written at the end of a game (victory or defeat):

```
===== GAME SUMMARY =====
Result:VICTORY (or DEFEAT)
Score: ...
Remaining Energy: ...
Remaining Time: ...
Objectives:
  Objective 1: Completed / Not completed
  ... (16 objectives)
Completed N of 16
```

The 16 objectives, in order: Master Key, Clue 4, Clue 2, Clue 7, Cabinet Unlocked, Train Key, Fuse Collected, Fuse Installed, Lift Pass, Lift 2 Active, Passenger Rescued, Cat Carrier, Cat Secured, Train Prepared, Mission Won, Mission Failed.

### Test input files (`data/`)

Each file has the starting room on the first line, then one command per line. Feed one to the game with `./last_train < data/test_win.txt`.

- `test_win.txt`: a full walkthrough that collects the required items, unlocks the cabinet, and boards the train — ends in VICTORY. It is the run used for the sample files in `out/`.
- `test_defeat.txt`: repeatedly moves between F1-R1 and F1-R2 until Energy or Time reaches 0 — ends in DEFEAT, demonstrating the resource-exhaustion failure condition.

## 7. Design and memory safety

- Only primitive types and fixed-size arrays are used (`int`, `char`, `bool`, multi-dimensional parallel arrays). No structs and no classes.
- Fixed-size arrays mean there is no dynamic allocation in the modules listed above, so there is nothing to leak.
- Pointer arguments are checked for `NULL` before use, and room and floor numbers are range-checked before they index an array.
- File opens are checked, and a missing file makes the loader return false instead of crashing.
- Relative paths only (`./data/building.txt`, `./out/game_summary.txt`).

## 8. Verifying determinism

Run the same command sequence twice from the same initial state and compare the output files.

```bash
# Run 1
./last_train < data/test_win.txt
cp out/savegame.txt out/run1_save.txt
cp out/game_summary.txt out/run1_summary.txt

# Run 2 (same input, same initial state)
./last_train < data/test_win.txt

# Compare: no output from diff means the files are identical
diff out/run1_save.txt out/savegame.txt
diff out/run1_summary.txt out/game_summary.txt
```

On Windows, use `fc` instead of `diff`.

Identical results are expected because the game uses no random numbers and no clock, and always writes its files in the same fixed order.

## 9. Assumptions and limitations

- `building.txt` must keep its current layout (16 lines, same column positions), because the parser reads fixed positions.
- `validateStartingRoom` checks that the floor and room are in range and that the room has at least one connector that is not a wall or empty.

## 10. Sample run

A completed sample run is committed in `out/` (`savegame.txt` and `game_summary.txt`), produced by `data/test_win.txt`.
