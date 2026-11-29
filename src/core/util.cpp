#include<iostream>
using namespace std;
#include "util.h"
//clamp values into max and min values so it stays bound
int clampInt(int val, int minVal, int maxVal){
  if(val<minVal)
    return minVal;
  else if(val>maxVal)
    return maxVal;
  else
    return val;
}
bool stringEquals(const char* a ,const char* b){
  if(a == NULL)
    return false;
  if(b == NULL)
    return false;
    //compare characters upto '\0'
  int i = 0;
  while(a[i] != '\0' && b[i] != '\0' )
  {
     if(a[i] != b[i])
        return false;
     i = i+1;
    }
        return (a[i] == b[i]);
}
//print header banner if title is not null
void printHeader(const char* title)
{
    if(title == NULL)
      return;
    for(int i = 0; i < 43; i++){
      cout << "=";
}
  cout << endl;
  cout << title <<endl;
for(int i = 0; i < 43; i++)
{
    cout << "=";
  }
    cout << endl;
}
//push old terminal output off-screen
  void clearScreen()
  {
      for(int i=0; i<50; i++)
      {
        cout<< endl;
      }
   }
   //returns true if c is a space,'\r',tab,'\n'
        static bool isSpaceChar(char c)
        {
          if(c == ' ')
            return true;
          else if(c == '\r')
            return true;
          else if(c == '\t')
            return true;
          else if(c == '\n')
            return true;
          else 
            return false;

        }
        //remove extra spaces at start and end of text
        void trimWhitespace(char* str){

      if(str == NULL)
        return;
          int start = 0;
          //move start forward past spaces at the beginning
        while(isSpaceChar(str[start]))
        {
          start++;
        }
        //counts how many characters are in str before '\0'
        int len = 0;
      while(str[len] != '\0')
      {
         len++;
      }
      //moves end backward past spaces at the end
      int end = len-1;

      while(end >= start && isSpaceChar(str[end]))
      {
        end--;
    }

      int j = 0;
      //copies kept middle char to front
      for(int i = start; i <= end; i++)
      {
        str[j] = str[i];
        j = j + 1;
      }
        str[j] = '\0';
      
  }