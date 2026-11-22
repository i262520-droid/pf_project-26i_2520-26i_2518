#include<iostream>
using namespace std;
#include "util.h"
#include "level.h"
#include<fstream>
bool loadInitialState(const char* filename,
                      int& playerFloor, int& playerRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft)
                     {

ifstream fin(filename);
if(!fin)
 return false;
 char line[MAX_LINE_LEN];
 inventoryCount = 0;
 emergencyTripsLeft=0;
 playerFloor=1;
 playerRoom=1;
 for(int n=0; n<NUM_OBJECTIVES; n++)
 objectives[n] = false;
while (fin.getline(line, MAX_LINE_LEN)){
int colon=-1;
for(int i=0; line[i]!='\0'; i++){
    if(line[i]== ':'){
        colon=i;
        break;
    }
}
char key[MAX_NAME_LEN * 2];
char value[MAX_NAME_LEN * 2];
if(colon==-1)
    continue;
for(int i=0; i<colon; i++)
    key[i]=line[i];
key[colon]='\0';
int j=0;
for(int i=colon+1; line[i]!='\0'; i++){
  value[j]=line[i];
  j++;}
value[j]='\0';
trimWhitespace(value);
int num = 0;
for (int k = 0; value[k] != '\0'; k++)
  num = num * 10 + (value[k] - '0');
if(stringEquals(key, "INITIAL_ENERGY"))
  energy=num;
else if(stringEquals(key, "INITIAL_TIME"))
  time=num;
else if(stringEquals(key, "INITIAL_SCORE"))
 score=num;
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
        
