#include <iostream>
#include "level.h"
using namespace std;

int main()
{
int f = 0, r = 0, e = 0, t = 0, s = 0, invCount = 0, trips = 0;
char inv[MAX_INVENTORY_CAPACITY];
bool obj[NUM_OBJECTIVES] = { false };
bool ok = loadInitialState("data/initial-state.txt",
    f, r, e, t, s, inv, invCount, obj, trips);
cout << e << " " << t << " " << s << endl;   
cout << f << " " << r << " " << invCount << " " << trips << endl;
cout << "result: " << ok << endl;
int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR] = {0};
char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1] = {0};
char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM] = {0};
bool ok2 =loadBuildingMap("data/building.txt", horizontalConn, roomEntities, entityCounts);
cout << "map result:" << ok2 << endl;

for(int floorSlots =0; floorSlots < NUM_FLOORS; floorSlots ++)
{
  cout << "Floor " << (floorSlots + 1) << " ";
  cout << horizontalConn[floorSlots][0] << " ";
  cout << horizontalConn[floorSlots][1] << " ";
  cout << horizontalConn[floorSlots][2] << endl;
}
for (int floorNumber = 5; floorNumber >= 1; floorNumber--) 
{
    int floorSlot = floorNumber- 1;
    cout << "Floor " << floorNumber << endl;
    for (int roomNumber = 0; roomNumber < ROOMS_PER_FLOOR; roomNumber++) 
    {
        cout << "R" << roomNumber + 1 << " (" << entityCounts[floorSlot][roomNumber] << "): ";
        for (int itemNumber = 0; itemNumber < entityCounts[floorSlot][roomNumber]; itemNumber++) 
        {
            cout << roomEntities[floorSlot][roomNumber][itemNumber] << " ";
        }
        cout << endl;
    }
  }
return 0;
}
