#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "level.h"
#include "util.h"

#include <iostream>
#include <sstream>
#include <string>

using std::cout;
using std::cin;
using std::string;
// the same connection used in physics.cpp
const char CONN_STAIRS = 'S';
const char CONN_LIFT1  = '1';
const char CONN_LIFT2  = '2';
// the number of the emergency trips the emergency access card provide
const int EMERGENCY_TRIPS_GIVEN = 3;
// the place where the game files are saved
const char* const SAVE_FILE    = "./out/savegame.txt";
const char* const SUMMARY_FILE = "./out/game_summary.txt";
// the entered room or floor even exists in the building
static bool isRoomInsideBuilding(int floor, int room)
{
    if (floor < 1 || floor > NUM_FLOORS) 
      return false;
    if (room < 1 || room > ROOMS_PER_FLOOR) 
      return false;
    return true;
}
// lift 2 can work normally once the fuse is installed and we have got the lift pass
static void updateLift2Flag(bool objectives[NUM_OBJECTIVES])
{
    if (objectives[OBJ_FUSE_INSTALLED] && objectives[OBJ_LIFT_PASS])
        objectives[OBJ_LIFT2_ACTIVE] = true;
}
// the mission is completed if the train is ready and the passenger and the cat are safe
static void checkMissionVictory(bool objectives[NUM_OBJECTIVES], int& score)
{
    if (objectives[OBJ_MISSION_WON])
      return;   
    if (objectives[OBJ_TRAIN_PREPARED] && objectives[OBJ_PASSENGER_RESCUED] && objectives[OBJ_CAT_SECURED])
    {
        objectives[OBJ_MISSION_WON] = true;
        applyScoreDelta(score, SCORE_MISSION_VICTORY);
        cout << "MISSION COMPLETE!\n";
    }
}
// look for an item in a room and if it is give its position iff not then -1
static int findEntity(const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int floor, int room, int entityCount, char symbol)
{
    for (int i = 0; i < entityCount && i < MAX_ENTITIES_PER_ROOM; i++)
    {
        if (roomEntities[floor - 1][room - 1][i] == symbol) 
          return i;
    }
    return -1;
}
// remove the item at a given position from a room
static void removeEntityAt(char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int floor, int room, int& entityCount, int position)
{
    for (int i = position; i < entityCount - 1; i++)
    {
        roomEntities[floor - 1][room - 1][i] = roomEntities[floor - 1][room - 1][i + 1];
    }
    roomEntities[floor - 1][room - 1][entityCount - 1] = ENT_NONE;
    entityCount = entityCount - 1;
}
// which things can be picked up
static bool isCollectible(char symbol)
{
    return (symbol == ENT_MASTER_KEY || symbol == ENT_ENERGY_PACK || symbol == ENT_EMERGENCY_TOOLKIT || symbol == ENT_FUSE || symbol == ENT_LIFT_PASS || symbol == ENT_MEDICAL_KIT || symbol == ENT_EMERGENCY_CARD || symbol == ENT_CAT_CARRIER || symbol == ENT_OBSERVATION_TOKEN);
}
// energy packs,toolkit and token donot take place in the bag because they are used up immediately
static bool goesInBackpack(char symbol)
{
    return !(symbol == ENT_ENERGY_PACK || symbol == ENT_EMERGENCY_TOOLKIT || symbol == ENT_OBSERVATION_TOKEN);
}
// walk, climb or ride to another room
bool handleMoveCommand(int targetFloor, int targetRoom, int& currentFloor, int& currentRoom, int& energy, int& time, const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, int& emergencyTripsLeft, bool lift2Operational)
{
    if (!isRoomInsideBuilding(targetFloor, targetRoom))
    {
        cout << "That room does not exist\n";
        return false;
    }
    if (targetFloor == currentFloor && targetRoom == currentRoom)
    {
        cout << "You are already in that room\n";
        return false;
    }
    // is there any connection such as door, window, stairs or lift between the two rooms
    char connType = CONN_NONE;
    if (!isDirectlyConnected(currentFloor, currentRoom, targetFloor, targetRoom, horizontalConn, connType))
    {
        if (connType == CONN_SOLID_WALL)
            cout << "You cannot go through a wall\n";
        else
            cout << "There is no direct way from here to that room\n";
        return false;
    }
    // is the player allowed to use the connection
    if (connType == CONN_LIFT1 && !canUseLift1(currentFloor, targetFloor))
    {
        cout << "Lift 1 cannot take you there\n";
        return false;
    }
    if (connType == CONN_LIFT2 && !canUseLift2(currentFloor, targetFloor, lift2Operational, emergencyTripsLeft))
    {
        cout << "Lift 2 has no power, you can install the fuse at the control panel to use it\n";
        cout << "Or take the lift pass or use the emergency access card\n";
        return false;
    }
    if (!canTraverse(targetFloor, targetRoom, connType, inventory, inventoryCount, emergencyTripsLeft, lift2Operational))
    {
        if (connType == CONN_LOCKED_DOOR)
            cout << "The door is locked so you will need the master key.\n";
        else
            cout << "You cannot go that way right now.\n";
        return false;
    }
    int energyCost = COST_MOVE_ORDINARY_ENERGY;   // energy cost for using doors and stairs
    int timeCost   = COST_MOVE_ORDINARY_TIME;
    if (connType == CONN_WINDOW)
    {
        energyCost = COST_MOVE_WINDOW_ENERGY;
        timeCost   = COST_MOVE_WINDOW_TIME;
        cout << "You climb through the window.\n";
    }
    else if (connType == CONN_LIFT1 || connType == CONN_LIFT2)
    {
        energyCost = COST_MOVE_LIFT_ENERGY;
        timeCost   = COST_MOVE_LIFT_TIME;
        cout << "You ride the lift.\n";
    }
    else if (connType == CONN_STAIRS)
    {
        cout << "You take the stairs.\n";
    }
    else
    {
        cout << "You walk through the door.\n";
    }
    // emergency trip is used when the lift 2 is not repaired 
    if (connType == CONN_LIFT2 && !lift2Operational)
    {
        emergencyTripsLeft = emergencyTripsLeft - 1;
        cout << "Emergency trip is used and the trips left are " << emergencyTripsLeft << "\n";
    }
    applyResourceDelta(energy, time, energyCost, timeCost);
    currentFloor = targetFloor;
    currentRoom  = targetRoom;
    cout << "You are now on Floor " << currentFloor << " and room" << currentRoom << ".\n";
    return true;
}
// search the room to find the clue digits 
bool handleInspectCommand(int currentFloor, int currentRoom, int& energy, int& time, const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCount, bool objectives[NUM_OBJECTIVES], int& score)
{
    if (!isRoomInsideBuilding(currentFloor, currentRoom))
    {
        cout << "You are not inside the building!\n";
        return false;
    }
    // searching costs energy and time
    applyResourceDelta(energy, time, COST_INSPECT_ENERGY, COST_INSPECT_TIME);
    cout << "You search the room\n";
    renderRoomDetails(currentFloor, currentRoom, roomEntities, entityCount);
    // did the player discover a clue digit
    if (findEntity(roomEntities, currentFloor, currentRoom, entityCount, ENT_CLUE_4) != -1 && !objectives[OBJ_CLUE_4])
    {
        objectives[OBJ_CLUE_4] = true;
        applyScoreDelta(score, SCORE_CLUE_FOUND);
        cout << "You found the first digit of the code is 4!\n";
    }
    if (findEntity(roomEntities, currentFloor, currentRoom, entityCount, ENT_CLUE_2) != -1 && !objectives[OBJ_CLUE_2])
    {
        objectives[OBJ_CLUE_2] = true;
        applyScoreDelta(score, SCORE_CLUE_FOUND);
        cout << "You found the second digit of the code is 2!\n";
    }
    if (findEntity(roomEntities, currentFloor, currentRoom, entityCount, ENT_CLUE_7) != -1 && !objectives[OBJ_CLUE_7])
    {
        objectives[OBJ_CLUE_7] = true;
        applyScoreDelta(score, SCORE_CLUE_FOUND);
        cout << "You found the third digit of the code is 7!\n";
    }
    return true;
}
// pick an item up from the room
bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom, int& energy, int& time, int& score, char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int& entityCount, char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES])
{
    if (!isRoomInsideBuilding(currentFloor, currentRoom))
    {
        cout << "You are not inside the building!\n";
        return false;
    }
    // is the item really in the room
    int position = findEntity(roomEntities, currentFloor, currentRoom, entityCount, itemSymbol);
    if (position == -1)
    {
        cout << "That item is not in this room\n";
        return false;
    }
    if (!isCollectible(itemSymbol))
    {
        cout << "You cannot pick that up.\n";
        return false;
    }
    if (goesInBackpack(itemSymbol))
    {
        if (!addItem(inventory, inventoryCount, itemSymbol))
        {
            cout << "Your backpack is full!\n";
            return false;
        }
    }
    // the item can be picked so take it out of the room and pay the pickup price
    removeEntityAt(roomEntities, currentFloor, currentRoom, entityCount, position);
    applyResourceDelta(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);
    cout << "You picked up: " << getEntityName(itemSymbol) << ".\n";
    if (itemSymbol == ENT_MASTER_KEY)
    {
        objectives[OBJ_MASTER_KEY] = true;
        applyScoreDelta(score, SCORE_KEY_COLLECT);
        cout << "This key opens the locked door on floor 3\n";
    }
    else if (itemSymbol == ENT_ENERGY_PACK)
    {
        applyResourceDelta(energy, time, BONUS_ENERGY_PACK, 0);
        cout << "You feel stronger! Energy +" << BONUS_ENERGY_PACK << ".\n";
    }
    else if (itemSymbol == ENT_EMERGENCY_TOOLKIT)
    {
        applyResourceDelta(energy, time, BONUS_EMERGENCY_TOOLKIT, 0);
        cout << "You feel better! Energy +" << BONUS_EMERGENCY_TOOLKIT << ".\n";
    }
    else if (itemSymbol == ENT_OBSERVATION_TOKEN)
    {
        applyResourceDelta(energy, time, 0, BONUS_OBSERVATION_TOKEN);
        cout << "You gained extra time! Time +" << BONUS_OBSERVATION_TOKEN << ".\n";
    }
    else if (itemSymbol == ENT_FUSE)
    {
        objectives[OBJ_FUSE_COLLECTED] = true;
        cout << "Carry this to the Control Panel in Floor 3 room 4\n";
    }
    else if (itemSymbol == ENT_LIFT_PASS)
    {
        objectives[OBJ_LIFT_PASS] = true;
        applyScoreDelta(score, SCORE_LIFT_PASS);
        updateLift2Flag(objectives);
    }
    else if (itemSymbol == ENT_CAT_CARRIER)
    {
        objectives[OBJ_CAT_CARRIER] = true;
        cout << "Take this to the cat in floor 3 room 3\n";
    }
    else if (itemSymbol == ENT_MEDICAL_KIT)
    {
        cout << "Take this to the injured passenger in floor 4 room 1\n";
    }
    else if (itemSymbol == ENT_EMERGENCY_CARD)
    {
        cout << "This card gives you " << EMERGENCY_TRIPS_GIVEN << " emergency trips on Lift 2.\n";
    }
    return true;
}
bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom, int& energy, int& time, int& score, char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES])
{
    // fuse goes into the Control Panel in floor 3 room 4
    if (itemSymbol == ENT_FUSE)
    {
        if (!hasItem(inventory, inventoryCount, ENT_FUSE))
        {
            cout << "You do not have the Fuse.\n";
            return false;
        }
        if (currentFloor != 3 || currentRoom != 4)
        {
            cout << "Fuse only fits the control panel in floor 3 and room 4.\n";
            return false;
        }
        if (!installFuseControlPanel(inventory, inventoryCount, objectives, score))
        {
            cout << "The Fuse could not be installed.\n";
            return false;
        }
        applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
        updateLift2Flag(objectives);
        cout << "You  have installed the fuse!\n";
        if (objectives[OBJ_LIFT2_ACTIVE])
            cout << "Lift 2 now works normally.\n";
        else
            cout << "Lift 2 will work when you have the lift pass.\n";
        return true;
    }
    // medical Kit treats the passenger in floor 4 room 1
    if (itemSymbol == ENT_MEDICAL_KIT)
    {
        if (!hasItem(inventory, inventoryCount, ENT_MEDICAL_KIT))
        {
            cout << "You do not have the Medical Kit.\n";
            return false;
        }
        if (currentFloor != 4 || currentRoom != 1)
        {
            cout << "There is nobody to treat the passenger in floor 4 room 1\n";
            return false;
        }
        if (objectives[OBJ_PASSENGER_RESCUED])
        {
            cout << "The passenger has been rescued.\n";
            return false;
        }
        removeItem(inventory, inventoryCount, ENT_MEDICAL_KIT);
        objectives[OBJ_PASSENGER_RESCUED] = true;
        applyScoreDelta(score, SCORE_RESCUE_PASSENGER);
        applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
        cout << "You treat the injured passenger. Passenger Rescued!\n";
        checkMissionVictory(objectives, score);
        return true;
    }
    // cat carrier saves the cat in floor 3 room 3 
    if (itemSymbol == ENT_CAT_CARRIER)
    {
        if (!hasItem(inventory, inventoryCount, ENT_CAT_CARRIER))
        {
            cout << "You do not have the cat carrier.\n";
            return false;
        }
        if (currentFloor != 3 || currentRoom != 3)
        {
            cout << "There is no cat here, it is in floor 3 room 3.\n";
            return false;
        }
        if (objectives[OBJ_CAT_SECURED])
        {
            cout << "The cat is safe.\n";
            return false;
        }
        removeItem(inventory, inventoryCount, ENT_CAT_CARRIER);
        objectives[OBJ_CAT_SECURED] = true;
        applyScoreDelta(score, SCORE_SECURE_CAT);
        applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
        cout << "Cat Secured!\n";
        checkMissionVictory(objectives, score);
        return true;
    }
    // train key prepares the train in floor 5 room 2
    if (itemSymbol == ENT_CABINET_TRAIN_KEY)
    {
        if (!objectives[OBJ_TRAIN_KEY])
        {
            cout << "You do not have the Train Key yet. Open the cabinet in floor 5 room 1 first.\n";
            return false;
        }
        if (currentFloor != 5 || currentRoom != 2)
        {
            cout << "The train is at the Boarding Platform floor 5 room 2\n";
            return false;
        }
        if (objectives[OBJ_TRAIN_PREPARED])
        {
            cout << "The train is prepared.\n";
            return false;
        }
        objectives[OBJ_TRAIN_PREPARED] = true;
        applyScoreDelta(score, SCORE_PREPARE_TRAIN);
        applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
        cout << "You start the engine. The train is Prepared!\n";
        if (!objectives[OBJ_PASSENGER_RESCUED] || !objectives[OBJ_CAT_SECURED])
            cout << "The passenger and the cat still need to be rescued.\n";
        checkMissionVictory(objectives, score);
        return true;
    }
    // master key is used automatically
    if (itemSymbol == ENT_MASTER_KEY)
    {
        cout << "Walk through the locked door in floor 3 room 1 or floor 3 room 2 while carrying the key.\n";
        return false;
    }
    cout << "You cannot use that.\n";
    return false;
}
// type the 3-digit code on the cabinet in floor 5 room 1
bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom, bool objectives[NUM_OBJECTIVES], int& score, char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int& entityCount)
{
    // cabinet must be in the room we are standing in
    if (!isRoomInsideBuilding(currentFloor, currentRoom) || findEntity(roomEntities, currentFloor, currentRoom, entityCount, ENT_CABINET_TRAIN_KEY) == -1)
    {
        cout << "There is no cabinet in this room.\n";
        return false;
    }
    if (objectives[OBJ_CABINET_UNLOCKED])
    {
        cout << "The cabinet is open.\n";
        return false;
    }
    if (!verifyCabinetCode(code, objectives))
    {
        cout << "The cabinet remains closed either the code is wrong\n";
        cout << "Or you have not found all three clue digits yet.\n";
        return false;
    }
    objectives[OBJ_CABINET_UNLOCKED] = true;
    applyScoreDelta(score, SCORE_CABINET_UNLOCK);
    objectives[OBJ_TRAIN_KEY] = true;
    applyScoreDelta(score, SCORE_TRAIN_KEY);
    cout << "The cabinet is open and you can take the train key.\n";
    return true;
}
bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES])
{
    if (objectives[OBJ_MISSION_WON]) 
      return true;      
    if (objectives[OBJ_MISSION_FAILED]) 
      return true;
    if (energy <= 0) 
      return true;
    if (time <= 0)
      return true;
    return false;
}
static void showHelp()
{
    cout << "\nCOMMANDS:\n";
    cout << "  move <floor> <room>   go to a connected room      (example: move 2 1)\n";
    cout << "  inspect               search the room             (finds clue digits)\n";
    cout << "  collect <item>        pick up an item             (example: collect <)\n";
    cout << "  use <item>            use an item you carry       (example: use *)\n";
    cout << "  unlock <code>         open the cabinet            (example: unlock 123)\n";
    cout << "  map                   show the building map\n";
    cout << "  goals                 show your objectives checklist\n";
    cout << "  save / load           save or load your game\n";
    cout << "  help                  show this list\n";
    cout << "  quit                  save the game and leave\n";
}
// main game loop 
void runSimulation(int& playerFloor, int& playerRoom, int& energy, int& time, int& score, char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft, char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    string line;
    // choose where to start or load a saved game
    bool hasStarted = false;
    while (!hasStarted)
    {
        cout << "\nEnter your starting room:\n";
        cout << "Or type load to continue a saved game: ";
        if (!std::getline(cin, line))
        {
            cout << "\nNo input.\n";
            return;
        }
        if (line == "load")
        {
            if (loadGameStateFromFile(SAVE_FILE, playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, objectives, emergencyTripsLeft, roomEntities, entityCounts))
            {
                cout << "Saved game loaded.\n";
                hasStarted = true;
            }
            else
            {
                cout << "Can not load a saved game.\n";
            }
        }
        else
        {
            std::istringstream numbers(line);
            int startFloor = 0;
            int startRoom = 0;
            if (numbers >> startFloor >> startRoom && validateStartingRoom(startFloor, startRoom, horizontalConn))
            {
                playerFloor = startFloor;
                playerRoom = startRoom;
                hasStarted = true;
            }
            else
            {
                cout << "Not a valid starting room. Try again.\n";
            }
        }
    }
    showHelp();
    // play, one command at a time 
    bool playerQuit = false;
    while (!playerQuit)
    {
        updateLift2Flag(objectives);
        // the player must be standing in a real room
        if (!isRoomInsideBuilding(playerFloor, playerRoom))
        {
            cout << "Error:the playr is in the room that doesnot even exist so stopping the game.\n";
            return;
        }
        // the game is over or not 
        if (checkEndConditions(energy, time, objectives)) 
          break;
        // show status and ask for a command
        renderDashboard(playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, emergencyTripsLeft);
        cout << "\nCommand: ";
        if (!std::getline(cin, line))
        {
            // if input ended save and stop.
            saveGameStateToFile(SAVE_FILE, playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, objectives, emergencyTripsLeft, roomEntities, entityCounts);
            cout << "\nInput ended. Game saved.\n";
            return;
        }
        // split the line into words and the first word is the command.
        std::istringstream words(line);
        string command;
        words >> command;
        int f = playerFloor - 1;
        int r = playerRoom - 1;
        if (command == "")
        {
            continue;   // empty line so ask again for the command
        }
        else if (command == "help")
        {
            showHelp();
        }
        else if (command == "move")
        {
            int targetFloor = 0;
            int targetRoom = 0;
            if (!(words >> targetFloor >> targetRoom))
            {
                cout << "Move <floor> <room> (example: move 2 1)\n";
            }
            else
            {
                handleMoveCommand(targetFloor, targetRoom, playerFloor, playerRoom, energy, time, horizontalConn, inventory, inventoryCount, emergencyTripsLeft, objectives[OBJ_LIFT2_ACTIVE]);
            }
        }
        else if (command == "inspect")
        {
            handleInspectCommand(playerFloor, playerRoom, energy, time, roomEntities, entityCounts[f][r], objectives, score);
        }
        else if (command == "collect")
        {
            string item;
            words >> item;
            if (item.size() != 1)
            {
                cout << "Collect <item symbol> (example: collect <)\n";
            }
            else if (handleCollectCommand(item[0], playerFloor, playerRoom, energy, time, score, roomEntities, entityCounts[f][r], inventory, inventoryCount, objectives))
            {
                // emergency access card gives the player emergency trips
                if (item[0] == ENT_EMERGENCY_CARD)
                    emergencyTripsLeft = EMERGENCY_TRIPS_GIVEN;
            }
        }
        else if (command == "use")
        {
            string item;
            words >> item;
            if (item.size() != 1)
            {
                cout << "Use <item symbol> (example: use *)\n";
            }
            else
            {
                handleUseCommand(item[0], playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, objectives);
            }
        }
        else if (command == "unlock")
        {
            string code;
            words >> code;
            if (code.empty())
            {
                cout << "Unlock <code> (example: unlock 123)\n";
            }
            else if (handleUnlockCabinetCommand(code.c_str(), playerFloor, playerRoom, objectives, score, roomEntities, entityCounts[f][r]))
            {
                applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
            }
        }
        else if (command == "map")
        {
            renderAsciiBuilding(playerFloor, playerRoom);
        }
        else if (command == "goals")
        {
            renderObjectivesChecklist(objectives);
        }
        else if (command == "save")
        {
            if (saveGameStateToFile(SAVE_FILE, playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, objectives, emergencyTripsLeft, roomEntities, entityCounts))
                cout << "Game saved.\n";
            else
                cout << "Can not save the game.\n";
        }
        else if (command == "load")
        {
            if (loadGameStateFromFile(SAVE_FILE, playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, objectives, emergencyTripsLeft, roomEntities, entityCounts))
                cout << "Saved game loaded.\n";
            else
                cout << "Could not load the saved game.\n";
        }
        else if (command == "quit")
        {
            if (saveGameStateToFile(SAVE_FILE, playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, objectives, emergencyTripsLeft, roomEntities, entityCounts))
                cout << "Game saved. Goodbye!\n";
            else
                cout << "Could not save the game. Goodbye!\n";
            playerQuit = true;
        }
        else
        {
            cout << "Unknown command. Type 'help' to see the list.\n";
        }
    }
    if (playerQuit) 
      return;   // the player left the game on purpose
    bool victory = objectives[OBJ_MISSION_WON];
    if (!victory)
    {
        objectives[OBJ_MISSION_FAILED] = true;
        cout << "\nMissiion Failed.\n";
    }
    else
    {
        cout << "\nVictory\n";
    }
    cout << "Final score: " << score << "\n";
    renderObjectivesChecklist(objectives);
    writeGameSummaryReport(SUMMARY_FILE, score, energy, time, objectives, victory);
    cout << "A summary was written to " << SUMMARY_FILE << "\n";
}
