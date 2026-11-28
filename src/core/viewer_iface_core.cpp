#include "viewer_iface.h"
#include "util.h"
#include "level.h" 
#include <iostream>
using namespace std;
//show player location, stats, and held items on screen
void renderDashboard(int playerFloor, int playerRoom, int energy, int time, int score,
                     const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                     int emergencyTripsLeft)
{
    cout<< "Location: F" << playerFloor << "-R" << playerRoom<< endl;
    cout<< "Energy: " << energy << "/" << MAX_ENERGY << endl;
    cout<< "Time: " << time << "/" << MAX_TIME << endl;
    cout<< "Score: " << score << endl;
    cout<< "Emergency trips left: " << emergencyTripsLeft << endl;

    cout<< "Inventory: ";
    if(inventoryCount == 0)
    {
        cout<< "empty";
    }
    else
    {
        //print each items name in inventory
        for(int i = 0; i < inventoryCount; i++)
        {
          cout<< getEntityName(inventory[i]);
          if(i < inventoryCount - 1)
            cout<< ", ";
        }
    }
    cout<< endl;
}
//print room label and check if floor and room numbers are valid
   void renderRoomDetails(int floor, int room,
                       const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                       int entityCount)
{
    if(floor < 1|| floor > NUM_FLOORS|| room < 1 || room > ROOMS_PER_FLOOR)
    {
      cout << "Invalid room." << endl;
      return;
    }
//prints which floor and room the player is looking at
    cout << "Room F" << floor << "-R" << room << endl;
    if(entityCount == 0)
    {
        cout << "Nothing here." << endl;
        return;
    }
//prints each items symboland name in this room
    for(int i = 0; i < entityCount; i++)
    {
        char e = roomEntities[floor - 1][room - 1][i];
        cout << " " << e << " : " << getEntityName(e) << endl;
    }
}
//draw simple building map showing where player p is
void renderAsciiBuilding(int playerFloor, int playerRoom)
{
    for(int f=NUM_FLOORS; f>=1; f--)         //top to 1
    {
        for(int r=1; r<=ROOMS_PER_FLOOR; r++)           //1 to 4
        {
            if (f == playerFloor && r == playerRoom)
              cout << "[P]";
            else
              cout << "[ ]";
        }
              cout << endl;
    }
}
//prints all 16 goals
void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES])
{

   const char* names[NUM_OBJECTIVES] = {
    "Master Key", "Clue 4", "Clue 2", "Clue 7",
    "Cabinet Unlocked", "Train Key", "Fuse Collected", "Fuse Installed",
    "Lift Pass", "Lift 2 Active", "Passenger Rescued", "Cat Carrier",
    "Cat Secured", "Train Prepared", "Mission Won", "Mission Failed"
};  

    for(int i=0; i<NUM_OBJECTIVES; i++)
    {
      if (objectives[i])
        cout << "[X] ";
     else
        cout << "[ ] ";
    cout<<names[i] << endl;
    }
}        
