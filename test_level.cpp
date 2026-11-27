#include <iostream>
#include "level.h"
using namespace std;

int main(){
int f = 0, r = 0, e = 0, t = 0, s = 0, invCount = 0, trips = 0;
char inv[MAX_INVENTORY_CAPACITY];
bool obj[NUM_OBJECTIVES] = { false };
bool ok = loadInitialState("data/initial-state.txt",
    f, r, e, t, s, inv, invCount, obj, trips);
cout<<e<<" "<< t<< " "<< s << endl;   
cout<<f<<" " << r << " " << invCount <<" " << trips << endl;
cout << "result: " << ok << endl;
return 0;
}
