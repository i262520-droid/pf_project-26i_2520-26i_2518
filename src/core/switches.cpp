#include "switches.h"
#include "util.h"
#include "physics.h"

// lift1 only works for floor 1 or 2 and it is always working
bool canUseLift1(int fromFloor, int toFloor)
{
  bool startsOnFloor1or2 = (fromFloor == 1 || fromFloor == 2);
  bool endsOnFloor1or2 = (toFloor == 1 || toFloor == 2);
  if(!startsOnFloor1or2 || !endsOnFloor1or2)
    return false;
  if(fromFloor == toFloor)
    return false;
  return true;
}
// lift2 is only for floor 2,4,5 and it always skips floor 3 and it needs power (is repaired or emergency trip left)
bool canUseLift2(int fromFloor, int toFloor, bool lift2Operational, int emergencyTripsLeft)
{
  bool startOk = (fromFloor == 2 || fromFloor == 4 || fromFloor == 5);
  bool endOk = (toFloor == 2 || toFloor == 4 || toFloor == 5);
  if(!startOk || !endOk)
    return false;
  if(fromFloor == toFloor)
    return false;
  if(lift2Operational)   //it is repaired so it works normally
    return true;
  if(emergencyTripsLeft > 0)   //it is not repaired so emergency trips left needed
    return true;    
  return false;
}
// floor3 is locked and can only be opened if we have a master key
bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY],int inventoryCount){
  return hasItem(inventory, inventoryCount, ENT_MASTER_KEY);}
// if the player has fuse in his bag this puts the fuse into the control panel 
// and when the fuse leaves the bag and palyer earns points because of this
// and the simulator checks whether we are at the floor3 room4 where the control panel is
bool installFuseControlPanel(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES], int& score)
{
    if (objectives[OBJ_FUSE_INSTALLED]) // if the fuse is already installed so there is nothing to do
      return false;
    if (!removeItem(inventory, inventoryCount, ENT_FUSE))   // if fuse is not installed check the bag 
      return false;               // and removeItem finds the fuse and removes it from bag and return true otherwise false
    objectives[OBJ_FUSE_INSTALLED] = true;
    applyScoreDelta(score, SCORE_INSTALL_FUSE);
    return true;
}
// the player has to find clues and there are three clue digits
// and the code user types the correct code that is 427
// by finding the cabinet code player can open the cabinet which has the train key 
bool verifyCabinetCode(const char* enteredCode, const bool objectives[NUM_OBJECTIVES])
{
    if (enteredCode == nullptr)    // if nothing is entered it returns false
      return false;  
    if (!objectives[OBJ_CLUE_4]) 
      return false;
    if (!objectives[OBJ_CLUE_2]) 
      return false;
    if (!objectives[OBJ_CLUE_7]) 
      return false;
    if (enteredCode[0] == '4' && enteredCode[1] == '2' && enteredCode[2] == '7' && enteredCode[3] == '\0')
        return true;              // enteredCode is a cstring that needs that always ends with a null terminator
    return false;
}
