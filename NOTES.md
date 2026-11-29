Notes
Short notes on what each function does, how it works and what its limits are.

util.cpp (Aysha Zia)

clampInt(val, min, max): keeps a value between min and max. Assumes min is not greater than max.

stringEquals(a, b): compares two C-strings letter by letter until '\0'. Returns false if either pointer is NULL.

printHeader(title): prints the title between two lines of 43 = characters. Does nothing if the title is NULL.

clearScreen(): prints 50 blank lines to push old output off the screen. Portable, but it does not really clear the terminal.

isSpaceChar(c): true for space, tab, '\r' and '\n'. It does not cover other whitespace such as '\v' or '\f'.

trimWhitespace(str): removes spaces, tabs, '\r' and '\n' from both ends of a string, in place. It finds the start and end of the real text, copies the middle part to the front, then adds '\0'. The buffer must be modifiable, so it cannot be a string literal.

level.cpp (Aysha Zia)

loadInitialState: reads KEY: value lines from initial-state.txt. It splits at the colon, trims the value, and uses stringEquals to choose the field. Unknown keys are ignored. The start floor and room are set to 1 and 1 because the player chooses the start room.

loadBuildingMap: reads the 16 lines of building.txt and fills horizontalConn, roomEntities and entityCounts. It reads fixed positions: names row 2 + (5 - floor) * 3, items on the next row, room start column 9 + room * 12, connector columns 20, 32 and 44. The file layout must not change.

validateStartingRoom: checks floor 1 to 5 and room 1 to 4, then requires at least one neighbouring connector that is not a wall or empty. It is a local check, not a full reachability search.

getEntityName: turns an item symbol into its name with a switch. Unknown symbols return "unknown".

logger.cpp (Aysha Zia)

saveGameStateToFile: writes the game state in a fixed order: floor and room, energy time score, emergency trips, inventory count, inventory items, 16 objective flags, then each room's item count and items. Returns false if the file cannot open.

loadGameStateFromFile: reads the same order back. It rejects an inventory count outside 0 to 10 and a room item count outside 0 to 5, and checks the stream at the end.

writeGameSummaryReport: writes the result, score, remaining energy and time, the 16 objectives and how many were completed. Used for both victory and defeat.

viewer_iface_core.cpp (Aysha Zia)

renderDashboard: prints location, energy, time, score, emergency trips and inventory names.

renderRoomDetails: checks the floor and room are valid, then lists each item with its name.

renderAsciiBuilding: prints a 5 by 4 grid from floor 5 down to floor 1, with [P] at the player.

renderObjectivesChecklist: prints the 16 objectives as [X] or [ ].

simulator.cpp, physics.cpp, switches.cpp (Shafaq Naveed)

physics.cpp

isDirectlyConnected: checks both rooms exist and differ. On one floor only neighbours count, and the horizontalConn letter must be a door, window or locked door. Between floors it uses fixed rules for stairs, Lift 1 and Lift 2 (not read from the map). Gives the link type in outConnType.

canTraverse: says if a link may be used. Doors, windows, stairs and Lift 1 are always open. The locked door needs the Master Key, Lift 2 needs repair or an emergency trip, and walls are refused.

applyResourceDelta: adds the change to Energy and Time, then keeps both between 0 and their maximum from config.h.

applyScoreDelta: adds points and never lets the score go below 0.

hasItem / addItem / removeItem: backpack helpers. addItem returns false when all 10 slots are full. removeItem removes only the first match and slides the rest left.

Helpers (roomExists, isLift2Floor, isLift1Room): small yes/no checks used by isDirectlyConnected.

switches.cpp

canUseLift1: true if both floors are 1 or 2 and different.

canUseLift2: true if both floors are 2, 4 or 5 and different, and Lift 2 is repaired or an emergency trip is left. The simulator uses up the trip.

unlockFloor3Door: true if the Master Key is in the backpack. The key is not used up.

installFuseControlPanel: false if the fuse is already installed or not in the backpack. Otherwise removes the fuse, sets the flag and adds 20 points. The simulator checks the room and charges the price.

verifyCabinetCode: false for a NULL code or a missing clue flag. Compares the characters with 4, 2, 7 and '\0', so 4270 and 42 fail. The code is fixed in the function.

simulator.cpp

handleMoveCommand: checks the room exists, differs, is linked and allowed, then charges the price (door or stairs -2/-1, window -3/-2, lift -4/-3) and moves the player. Lift 2 without repair uses an emergency trip. A refused move costs nothing. It does no path search.

handleInspectCommand: charges the inspect price, shows the room and marks clue digits 4, 2 and 7 as found (10 points each, once). The price is charged even if nothing is found.

handleCollectCommand: the item must be in the room, collectible, and fit in the backpack if it needs a slot. Removes it from the room, charges the pickup price and applies its effect. runSimulation sets the 3 emergency trips after the card is collected.

handleUseCommand: handles the Fuse (F3-R4), Medical Kit (F4-R1), Cat Carrier (F3-R3) and Train Key (F5-R2). Each case checks the item, the room and that the job is not done, then charges the use price and gives points. The Master Key is refused because it works by itself at the locked door.

handleUnlockCabinetCommand: needs the cabinet in the room, not yet open, and a code that passes verifyCabinetCode. Gives 30 + 10 points. A wrong code costs nothing, so tries are unlimited once the clues are found.

checkEndConditions: true if the mission is won or failed, or Energy or Time is 0 or less. Victory is checked first.

runSimulation: asks for a start room (validateStartingRoom) or load. Each turn it checks the game is not over, shows the dashboard, reads one line and calls the matching handler. End of input saves and stops, and quit saves without a report. At the end it writes the summary report. Item symbols must be one character and file paths are fixed (./out/...).

Helpers (updateLift2Flag, checkMissionVictory, findEntity, removeEntityAt, isCollectible, goesInBackpack, showHelp): switch Lift 2 on (fuse installed and pass owned), give the +100 bonus once (train, passenger and cat done), and find, remove and classify room items. showHelp prints the command list.
