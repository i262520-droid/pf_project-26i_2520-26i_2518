#include "physics.h"
#include "util.h"
#include "switches.h"

const char CONN_STAIRS = 'S';
const char CONN_LIFT1 = '1';
const char CONN_LIFT2 = '2';
// the floor or room the player entered really exist or not
static bool isRoomInsideBuilding(int floor, int room)
{
  if(floor < 1 || floor > NUM_FLOORS)
    return false;
  if(room < 1 || room > ROOMS_PER_FLOOR)
    return false;
  return true;
}
// lift 2 can only go to floor 2,4 and 5
static bool isLift2Floor(int floor)
{
  return (floor == 2 || floor == 4 || floor == 5);
}
// lift 1 is only reached from room 2 or room 3
static bool isLift1Room(int room)
{
  return (room == 2 || room == 3);
}
// are the two rooms directly connected to each if they are then the outConnType tell us how
bool isDirectlyConnected(int fromF, int fromR, int toF, int toR, const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], char& outConnType)
{
  outConnType = CONN_NONE;   // assuming that they are not connected to each other
  // both connected rooms must exist and they should be two different rooms
  if (!isRoomInsideBuilding(fromF, fromR)) 
    return false;
  if (!isRoomInsideBuilding(toF, toR))  
    return false;
  if (fromF == toF && fromR == toR) 
    return false;
 // if the player wants to travel on the same floor (walk left or right)
    if (fromF == toF)
    {
        // the player can only through the neighbouring rooms because only they can touch (room 1-2, 2-3 or 3-4)
        int difference = toR - fromR;
        if (difference != 1 && difference != -1) 
          return false;
        // The map stores the link on the left room's number
        int leftRoom = fromR;
        if (toR < fromR) 
          leftRoom = toR;    //rooms starts from left such as 1,2,3,4 if 2<3 then left room will be 2
        char type = horizontalConn[fromF - 1][leftRoom - 1];
        outConnType = type;
        // the player can only cross doors, windows and the locked door but cannot cross walls or empty spaces        
        if (type == CONN_DOOR || type == CONN_WINDOW || type == CONN_LOCKED_DOOR)
            return true;
        return false;
    }
    // it the player wants to travel between different floors (stairs or lifts)
    // we need to find which of the two floors is lower and which is higher.
    int lowFloor = fromF;
    int highFloor = toF;
    if (toF < fromF)
    {
        lowFloor = toF;
        highFloor = fromF;
    }
    // through the staircase player can always travel from room 1 to room 1 between different floors
    //  stairs 1 is between floor 1 and 2 and stairs 2 is between floor 2 and 3
    //  stairs 3 is between floor 4 and 5 and there are no stairs between 3 and 4
    if (fromR == 1 && toR == 1)
    {
        if (lowFloor == 1 && highFloor == 2) 
        { 
          outConnType = CONN_STAIRS; 
          return true; 
        }
        if (lowFloor == 2 && highFloor == 3) 
        { 
          outConnType = CONN_STAIRS; 
          return true; 
        }
        if (lowFloor == 4 && highFloor == 5) 
        { 
          outConnType = CONN_STAIRS; 
          return true; 
        }
    }
    // lift 1 works only for floor1 and floor2 and from room 2 or room 3
    if (lowFloor == 1 && highFloor == 2 && isLift1Room(fromR) && isLift1Room(toR))
    {
        outConnType = CONN_LIFT1;
        return true;
    }
    // lift 2 works only for room 4 on floors 2, 4 and 5
    if (fromR == 4 && toR == 4 && isLift2Floor(fromF) && isLift2Floor(toF))
    {
        outConnType = CONN_LIFT2;
        return true;
    }
    return false;   // return false if nothing connects these two rooms
}
// the rooms are connected but is the player allowed to travel between them
bool canTraverse(int targetFloor, int targetRoom, char connType, const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, int emergencyTripsLeft, bool lift2Operational)
{
    if (!isRoomInsideBuilding(targetFloor, targetRoom)) 
      return false;
    // the doors, windows, stairs and Lift 1 are always open so player is allowed to travel through them
    if (connType == CONN_DOOR)   
      return true;
    if (connType == CONN_WINDOW) 
      return true;
    if (connType == CONN_STAIRS) 
      return true;
    if (connType == CONN_LIFT1)  
      return true;
    // the locked doors of the rooms on the floor3 needs the master key in the bag to be unlocked
    if (connType == CONN_LOCKED_DOOR)
        return unlockFloor3Door(inventory, inventoryCount);
    // lift2 works only if it has been repaired or we still have emergency trips left
    if (connType == CONN_LIFT2)
    {
        if (lift2Operational) 
          return true;
        if (emergencyTripsLeft > 0) 
          return true;
        return false;
    }
    // player cannot cross through walls or anything unkown
    return false;
}
// change in energy and time and they must remain between 0 and maximum
void applyResourceDelta(int& energy, int& time, int deltaEnergy, int deltaTime)
{
    energy = energy + deltaEnergy;
    time = time + deltaTime;
    if (energy > MAX_ENERGY) 
      energy = MAX_ENERGY;
    if (energy < 0)          
      energy = 0;
    if (time > MAX_TIME) 
      time = MAX_TIME;
    if (time < 0)        
      time = 0;
}
// the Score can never be less than 0
void applyScoreDelta(int& score, int deltaScore)
{
    score = score + deltaScore;
    if (score < 0) 
      score = 0;
}
// inventoryCount counts how many slots are use in the bag
// is the item present in bag
bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, char itemSymbol)
{
    for (int i = 0; i < inventoryCount && i < MAX_INVENTORY_CAPACITY; i++)
    {
        if (inventory[i] == itemSymbol) 
          return true;
    }
    return false;
}
// put item in the bag and if the bag is already full it returns false
bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol)
{
    if (inventoryCount < 0) 
      return false;
    if (inventoryCount >= MAX_INVENTORY_CAPACITY) 
      return false;
    inventory[inventoryCount] = itemSymbol;
    inventoryCount = inventoryCount + 1;
    return true;
}
// take item out of the bag and returns false if the item is not present in the bag
bool removeItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol)
{
    int position = -1;
    for (int i = 0; i < inventoryCount && i < MAX_INVENTORY_CAPACITY; i++)
    {
        if (inventory[i] == itemSymbol)
        {
            position = i;
            break;
        }
    }
    if (position == -1) 
      return false;   // the intended item is not found
    // now if the item is found and removed then slide everything after it one step to the left to close the gap
    for (int i = position; i < inventoryCount - 1; i++)
    {
        inventory[i] = inventory[i + 1];
    }
    inventoryCount = inventoryCount - 1;
    return true;
}
