#include<iostream>
using namespace std;
#include "util.h"
int clampInt(int val, int minVal, int maxVal){
  if(val<minVal)
  return minVal;
  else if(val>maxVal)
  return maxVal;
  else
   return val;
}
bool stringEquals(const char* a ,const char* b){
  if(a==NULL)
    return false;
  if(b==NULL)
  return false;
  int i=0;
  while(a[i] !='\0' && b[i] !='\0' ){
     if(a[i] != b[i])
     return false;
     i=i+1;}
return (a[i] == b[i]);
}
void printHeader(const char* title)
{
  if(title==NULL)
  return;
  for(int i=0; i<43; i++){
  cout<<"=";}
cout<<endl;
cout<<title<<endl;
for(int i=0; i<43; i++){
  cout<<"=";}
  cout<<endl;
}
  void clearScreen(){
      for(int i=0; i<50; i++){
      cout<< endl;}
        }