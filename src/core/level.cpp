#include <iostream>
using namespace std;
#include "util.h"
#include "level.h"
#include <fstream>
//read starting values from the file, (floor room, energy, time, score)
bool loadInitialState(const char *filename,
                      int &playerFloor, int &playerRoom,
                      int &energy, int &time, int &score,
                      char inventory[MAX_INVENTORY_CAPACITY], int &inventoryCount,
                      bool objectives[NUM_OBJECTIVES], int &emergencyTripsLeft)
{
    //open initial state file
    ifstream fin(filename);
    if (!fin)
        return false;
    char line[MAX_LINE_LEN];
    inventoryCount = 0;
    emergencyTripsLeft = 0;
    playerFloor = 1;
    playerRoom = 1;
    for(int n = 0;n < NUM_OBJECTIVES;n++)
        objectives[n] = false;
    for(int slotNumber = 0;slotNumber < MAX_INVENTORY_CAPACITY;slotNumber++)
          inventory[slotNumber] = ENT_NONE;
          //position of ':' that separate key and value
    while(fin.getline(line, MAX_LINE_LEN))
    {
        int colon = -1;
        for(int i = 0;line[i] != '\0';i++)
        {
            if(line[i] == ':')
            {
                colon = i;
                break;
            }
        }
        
        char key[MAX_NAME_LEN * 2];
        char value[MAX_NAME_LEN * 2];
        //skip lines with no ':'
        if(colon == -1)
            continue;
        int count = 0;
        while (line[colon + 1 + count] != '\0')
        {
           count++;
         }

if ( colon >= MAX_NAME_LEN * 2 || count >= MAX_NAME_LEN * 2 )
    continue;
            //copy text before the ':' into key
        for(int i = 0; i < colon; i++)
            key[i] = line[i];
            //end key string
        key[colon] = '\0';
        //copy text after the ':' into value
        int j = 0;
        for(int i = colon + 1; line[i] != '\0'; i++)
        {
            value[j] = line[i];
            j++;
        }
        //end the value string
        value[j] = '\0';
        //remove spaces and hidden 'backslash r'
        trimWhitespace(value);
        bool isNumber = (value[0] != '\0');
        int num = 0;
        for(int k = 0; value[k] != '\0'; k++)
        {
           if (value[k] < '0' || value[k] > '9' || num > 1000000)
           {
              isNumber = false;
              break;
           }
            num = num * 10 + (value[k] - '0');
        }
        if(stringEquals(key, "INITIAL_ENERGY") && isNumber)
            energy = clampInt(num, 0, MAX_ENERGY);
        else if(stringEquals(key, "INITIAL_TIME") && isNumber)
            time = clampInt(num, 0, MAX_TIME);
        else if(stringEquals(key, "INITIAL_SCORE") && isNumber)
            score = num;
        else if(stringEquals(key, "PASSENGER_RESCUED"))
            objectives[OBJ_PASSENGER_RESCUED] = stringEquals(value, "YES");
        else if(stringEquals(key, "CAT_RESCUED"))
            objectives[OBJ_CAT_SECURED] = stringEquals(value, "YES");
        else if(stringEquals(key, "CABINET_UNLOCKED"))
            objectives[OBJ_CABINET_UNLOCKED] = stringEquals(value, "YES");
        else if(stringEquals(key, "TRAIN_KEY_COLLECTED"))
            objectives[OBJ_TRAIN_KEY] = stringEquals(value, "YES");
        else if(stringEquals(key, "FUSE_INSTALLED"))
            objectives[OBJ_FUSE_INSTALLED] = stringEquals(value, "YES");
        else if(stringEquals(key, "LIFT_PASS_COLLECTED"))
            objectives[OBJ_LIFT_PASS] = stringEquals(value, "YES");
        else if(stringEquals(key, "TRAIN_PREPARED"))
            objectives[OBJ_TRAIN_PREPARED] = stringEquals(value, "YES");
    }
    fin.close();
    return true;
}
//read building drawing into 3 arrays
//connectors b/w rooms ,items in each room and the item count per room
//read floor from 5 to 1 
bool loadBuildingMap(const char* filename,
                     char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                     char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                     int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
 {
   ifstream fin(filename);
    if (!fin)
        return false;
//the drawing has 16 lines
char lines[16][MAX_LINE_LEN];
//how many lines have read so far
int linesRead=0;
while(linesRead < 16 && fin.getline(lines[linesRead], MAX_LINE_LEN))
    linesRead++;
        fin.close();
        if(linesRead<16)
        return false;
for(int floorSlot=0; floorSlot<NUM_FLOORS; floorSlot++)
{
    for(int roomNumber=0; roomNumber<ROOMS_PER_FLOOR; roomNumber++)
    {     
         //mark every item slot in this room as empty
        entityCounts[floorSlot][roomNumber] = 0;     
        for(int slotNumber=0; slotNumber<MAX_ENTITIES_PER_ROOM; slotNumber++)
        {
            roomEntities[floorSlot][roomNumber][slotNumber] = ENT_NONE;
        }
    }
}
//clear the connectors between rooms on every floor
for(int floorSlot=0; floorSlot<NUM_FLOORS; floorSlot++){
    for(int connector=0; connector<ROOMS_PER_FLOOR-1; connector++){
        horizontalConn[floorSlot][connector] = CONN_NONE;
    }
}

for(int floorNumber= 5; floorNumber>=1; floorNumber--)
{
   int roomNamesRow = 2+(5-floorNumber)*3;
   int itemsRow=roomNamesRow + 1;  // items are on next line
   int floorSlot=floorNumber - 1;  //array position for this floor

   for(int roomNumber =0;roomNumber < 4;roomNumber ++)
   {
    int roomStartClmn = 9+ roomNumber*12;
    
    for(int clmnNumber = roomStartClmn;clmnNumber <=roomStartClmn + 10;clmnNumber ++)
    {
        char symbol=lines[itemsRow][clmnNumber];
        if(symbol=='\0')
        break;
        if(symbol==' ' || symbol=='|')
        continue;
        if(entityCounts[floorSlot][roomNumber] < MAX_ENTITIES_PER_ROOM){
          roomEntities[floorSlot][roomNumber][entityCounts[floorSlot][roomNumber]] = symbol;
          entityCounts[floorSlot][roomNumber] ++;
    }
   }
}
//connector sit between rooms at fixed columns: 20,32,44
   horizontalConn[floorSlot][0] = lines[roomNamesRow][20];
   horizontalConn[floorSlot][1] = lines[roomNamesRow][32];
   horizontalConn[floorSlot][2] = lines[roomNamesRow][44];
}
//map loaded successfully
 return true;
}
//chechs that the floor and room are in range &that room has at least one exit that is not not wall or empty
bool validateStartingRoom(int startFloor, int startRoom,
                          const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1])
                          {
                            if(startFloor< 1 || startFloor > NUM_FLOORS)
                              return false;
                            
                            if(startRoom< 1 || startRoom > ROOMS_PER_FLOOR)
                              return false;
                            //convert array position(array at 0)
                            int floorSlot= startFloor - 1;
                            int roomSlot= startRoom - 1;

                            bool isExit =false;
                            if(roomSlot > 0)
                            {
                            char leftConn = horizontalConn[floorSlot][roomSlot-1];
                               if(leftConn != CONN_SOLID_WALL && leftConn != CONN_NONE)
                                  isExit = true;
                            }
                            //check connector on right if their is one
                           if(roomSlot < ROOMS_PER_FLOOR - 1)
                           {
                            //connector b/w this room and next one
                            char rightConn = horizontalConn[floorSlot][roomSlot];
                               if(rightConn != CONN_SOLID_WALL && rightConn != CONN_NONE)  //not wall and not an empty
                                  isExit = true;
                           }
                           if(isExit==false)
                              return false;
                           return true;
                    }
     //turns items symbol into its name                   
    const char* getEntityName(char entitySymbol)
    {
        switch(entitySymbol){
        case ENT_NONE:
            return "' '";
        case ENT_MASTER_KEY:
           return "Master Key";
        case ENT_ENERGY_PACK:
           return "Energy pack";
        case ENT_EMERGENCY_TOOLKIT:
           return "Emergency Toolkit";
        case ENT_CLUE_4:
           return "Clue Digit 4";
        case ENT_FUSE:
           return "Fuse";
        case ENT_CAT:
           return "Stranded Cat";
        case ENT_CONTROL_PANEL:
           return "Control Panel Terminal";
        case ENT_LIFT_PASS:
           return "Lift Pass";
        case ENT_PASSENGER:
           return "Stranded Passenger";
        case ENT_MEDICAL_KIT:
           return "Medical Kit";
        case ENT_EMERGENCY_CARD:
           return  "Emergency Access Card";
        case ENT_CLUE_2:
           return "Clue Digit 2";
        case ENT_CLUE_7:
           return "Clue Digit 7";
        case ENT_CABINET_TRAIN_KEY:
           return "Cabinet/Train Key";
        case ENT_CAT_CARRIER:
           return "Cat Carrier";
        case ENT_OBSERVATION_TOKEN:
           return "Observation Token";
        default:
           return "unknown";
    }

    }                



                            
