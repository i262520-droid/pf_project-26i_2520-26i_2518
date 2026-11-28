#include "logger.h"
#include "util.h"
#include <fstream>
using namespace std;
//write whole game state to a file in a fixed order
//position, resources, trips, inventory , objectives, room contents
//returns false if file can't open
bool saveGameStateToFile(const char* filename,
                         int playerFloor, int playerRoom,
                         int energy, int time, int score,
                         const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                         const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
                         const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                         const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
                         {
       ofstream fout(filename);             
       if(!fout){                            
        return false;
    }
    fout <<playerFloor << " "<<playerRoom << endl;  
    fout<< energy<< " " <<time<< " "<< score << endl;
    fout<<emergencyTripsLeft << endl;
    fout << inventoryCount << endl;  
    //wrie only the items player actually holds     
    for(int i = 0; i < inventoryCount; i++)
    {
        fout << inventory[i] << " ";         
    }
    fout << endl;
    for(int i = 0; i < NUM_OBJECTIVES; i++)
    { 
       if(objectives[i])   //objectives completed:write 1
       {
         fout << 1;                  
        }
        else{
            fout << 0;       
        }
        fout << " ";
    }
    fout << endl;
    //room contents:for every floor and room ,write the items 
    for(int f = 0;f < NUM_FLOORS;f++)
    { 
      for(int r = 0;r < ROOMS_PER_FLOOR;r++)
      {
        //num of items in this room
        fout << entityCounts[f][r] << " "; 
        //write each item stored in this room  
          for(int k = 0;k < entityCounts[f][r];k++)
          {
            //writes items symbol
            fout << roomEntities[f][r][k] << " ";       
            }
            fout << endl;
        }
    }
    fout.close();                    
    return true;
}
//read a saved game back in the same order it was written
//returns false if file can't open or a count is out of range
 bool loadGameStateFromFile(const char* filename,
                           int& playerFloor, int& playerRoom,
                           int& energy, int& time, int& score,
                           char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                           bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                           char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                           int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
                           {
       ifstream fin(filename);             
       if(!fin)
       {                            
        return false;
    }
    fin >> playerFloor >> playerRoom;  
    //read resources
    fin >> energy >>time >>score;
    fin >> emergencyTripsLeft;
    //num of items in inventory
    fin >> inventoryCount;  
//reject corrupted files so loop below can't go past the array
if(inventoryCount < 0 || inventoryCount > MAX_INVENTORY_CAPACITY)
{
    fin.close();
    return false;
}
//read each saved inventory item character from file
for(int i = 0;i < inventoryCount;i++)
{
    fin>> inventory[i];

}    
//read each objective flag(1 is true) 
    for(int i = 0;i < NUM_OBJECTIVES;i++)
    {
        int value;
        fin >>value;
    
        objectives[i] = (value == 1);
        }
        //read entitiesCount in each room 
         for(int f = 0;f < NUM_FLOORS;f++) {
    for (int r = 0; r < ROOMS_PER_FLOOR;r++) {
        fin >> entityCounts[f][r];
    //reject out of range entity counts before reading room items
if (entityCounts[f][r] < 0 || entityCounts[f][r] > MAX_ENTITIES_PER_ROOM)
{
    fin.close();
    return false;
   }
for(int e = 0;e < entityCounts[f][r]; e++) 
   {
    fin >> roomEntities[f][r][e];
    }
    }
  }
   if(!fin)
  {
     return false;
   }
fin.close();
return true;
                        }
void writeGameSummaryReport(const char* filename,
                            int score, int remainingEnergy, int remainingTime,
                            const bool objectives[NUM_OBJECTIVES], bool victory)
{
    //open summary files for writing
    ofstream fout(filename);
    if (!fout)
    {
        return;
    }

    fout <<"===== GAME SUMMARY ====="<< endl;
    if(victory) {
        fout << "Result:VICTORY" << endl;
    } else
    {
        fout << "Result:DEFEAT" << endl;
    }
    fout << "Score: "<< score << endl;
    fout << "Remaining Energy: "<< remainingEnergy << endl;
    fout << "Remaining Time: "<< remainingTime << endl;

    int completed = 0;
    fout << "Objectives:" << endl;
  for (int i = 0; i < NUM_OBJECTIVES; i++) {
        fout << "  Objective " << (i + 1) << ": ";
        if (objectives[i]) {
            fout << "Completed"<< endl;
            completed++;
        } else {
            fout << "Not completed"<< endl;
        }
    }
    fout << "Completed "<< completed << " of "<< NUM_OBJECTIVES << endl;
    fout.close();
}
