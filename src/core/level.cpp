#include <iostream>
using namespace std;
#include "util.h"
#include "level.h"
#include <fstream>
bool loadInitialState(const char *filename,
                      int &playerFloor, int &playerRoom,
                      int &energy, int &time, int &score,
                      char inventory[MAX_INVENTORY_CAPACITY], int &inventoryCount,
                      bool objectives[NUM_OBJECTIVES], int &emergencyTripsLeft)
{

    ifstream fin(filename);
    if (!fin)
        return false;
    char line[MAX_LINE_LEN];
    inventoryCount = 0;
    emergencyTripsLeft = 0;
    playerFloor = 1;
    playerRoom = 1;
    for (int n = 0; n < NUM_OBJECTIVES; n++)
        objectives[n] = false;
    for(int slotNumber = 0; slotNumber < MAX_INVENTORY_CAPACITY; slotNumber++)
          inventory[slotNumber] = ENT_NONE;
    while (fin.getline(line, MAX_LINE_LEN))
    {
        int colon = -1;
        for (int i = 0; line[i] != '\0'; i++)
        {
            if (line[i] == ':')
            {
                colon = i;
                break;
            }
        }
        char key[MAX_NAME_LEN * 2];
        char value[MAX_NAME_LEN * 2];
        if (colon == -1)
            continue;
        for (int i = 0; i < colon; i++)
            key[i] = line[i];
        key[colon] = '\0';
        int j = 0;
        for (int i = colon + 1; line[i] != '\0'; i++)
        {
            value[j] = line[i];
            j++;
        }
        value[j] = '\0';
        trimWhitespace(value);
        int num = 0;
        for (int k = 0; value[k] != '\0'; k++)
            num = num * 10 + (value[k] - '0');
        if (stringEquals(key, "INITIAL_ENERGY"))
            energy = num;
        else if (stringEquals(key, "INITIAL_TIME"))
            time = num;
        else if (stringEquals(key, "INITIAL_SCORE"))
            score = num;
        else if (stringEquals(key, "PASSENGER_RESCUED"))
            objectives[OBJ_PASSENGER_RESCUED] = stringEquals(value, "YES");
        else if (stringEquals(key, "CAT_RESCUED"))
            objectives[OBJ_CAT_SECURED] = stringEquals(value, "YES");
        else if (stringEquals(key, "CABINET_UNLOCKED"))
            objectives[OBJ_CABINET_UNLOCKED] = stringEquals(value, "YES");
        else if (stringEquals(key, "TRAIN_KEY_COLLECTED"))
            objectives[OBJ_TRAIN_KEY] = stringEquals(value, "YES");
        else if (stringEquals(key, "FUSE_INSTALLED"))
            objectives[OBJ_FUSE_INSTALLED] = stringEquals(value, "YES");
        else if (stringEquals(key, "LIFT_PASS_COLLECTED"))
            objectives[OBJ_LIFT_PASS] = stringEquals(value, "YES");
        else if (stringEquals(key, "TRAIN_PREPARED"))
            objectives[OBJ_TRAIN_PREPARED] = stringEquals(value, "YES");
    }
    fin.close();
    return true;
}

bool loadBuildingMap(const char* filename,
                     char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                     char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                     int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
   ifstream fin(filename);
    if (!fin)
        return false;

char lines[16][MAX_LINE_LEN];
int linesRead=0;
while(linesRead < 16 && fin.getline(lines[linesRead], MAX_LINE_LEN))
    linesRead++;
        fin.close();
        if(linesRead<16)
        return false;
for(int floorSlot=0; floorSlot<NUM_FLOORS; floorSlot++){
    for(int roomNumber=0; roomNumber<ROOMS_PER_FLOOR; roomNumber++){
        entityCounts[floorSlot][roomNumber] = 0;
        for(int slotNumber=0; slotNumber<MAX_ENTITIES_PER_ROOM; slotNumber++){
            roomEntities[floorSlot][roomNumber][slotNumber] = ENT_NONE;
        }
    }
}

for(int floorSlot=0; floorSlot<NUM_FLOORS; floorSlot++){
    for(int connector=0; connector<ROOMS_PER_FLOOR-1; connector++){
        horizontalConn[floorSlot][connector] = CONN_NONE;
    }
}

for(int floorNumber= 5; floorNumber>=1; floorNumber--)
{
   int roomNamesRow = 2+(5-floorNumber)*3;
   int itemsRow=roomNamesRow + 1;
   int floorSlot=floorNumber - 1;

   for(int roomNumber =0; roomNumber < 4; roomNumber ++)
   {
    int roomStartClmn = 9+ roomNumber*12;
    
    for(int clmnNumber = roomStartClmn; clmnNumber <=roomStartClmn + 10; clmnNumber ++)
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
horizontalConn[floorSlot][0] = lines[roomNamesRow][20];
horizontalConn[floorSlot][1] = lines[roomNamesRow][32];
horizontalConn[floorSlot][2] = lines[roomNamesRow][44];
}
 return true;
}

bool validateStartingRoom(int startFloor, int startRoom,
                          const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1])
                          {
                            if(startFloor< 1 || startFloor > NUM_FLOORS)
                              return false;
                            
                            if(startRoom< 1 || startRoom > ROOMS_PER_FLOOR)
                              return false;
                            
                            int floorSlot = startFloor - 1;
                            int roomSlot = startRoom - 1;

                            bool isExit =false;
                            if (roomSlot > 0)
                            {
                            char leftConn = horizontalConn[floorSlot][roomSlot-1];
                               if(leftConn != CONN_SOLID_WALL && leftConn != CONN_NONE)
                                  isExit = true;
                            }
                           if (roomSlot < ROOMS_PER_FLOOR - 1)
                           {
                            char rightConn = horizontalConn[floorSlot][roomSlot];
                               if(rightConn != CONN_SOLID_WALL && rightConn != CONN_NONE)
                                  isExit = true;
                           }
                           if(isExit==false)
                              return false;
                           return true;
                    }
                        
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



                            
