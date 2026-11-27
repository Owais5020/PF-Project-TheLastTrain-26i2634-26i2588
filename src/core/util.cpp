#include <iostream>
#include "util.h"
#include <cctype>
#include <cstdlib>

using namespace std;
// Primitive helper utilities, clamping, and screen control

int clampInt(int val, int minVal, int maxVal)
{
 if (val < minVal)
 {return minVal;}

 if (val > maxVal)
{return maxVal;}

return val;
}

void trimWhitespace(char* str)
{
 if (str == nullptr)
 {return;}

int start = 0;
while (str[start] != '\0' && isspace ((unsigned char)str[start]))
{
 start++;
}

int end =start;
while (str[end] !='\0')
{
    end++;
}

while (end > start && isspace((unsigned char)str[end -1]))
{
    end--;
}

int length = end - start;

for (int i = 0; i < length; i++)
{
    str[i] = str[start + i];
}
str[length] = '\0';
}

bool stringEquals(const char* a, const char* b)
{
    if (a==nullptr || b==nullptr)
    {
        return false;
    }
    
    int i=0;
    while (a[i] !='\0' && b[i] !='\0')
    {
        if (a[i] != b[i])
        {
            return false;
        }
        i++;
    }
    return a[i] == b[i];
}

void printHeader(const char* title)
{
    if (title == nullptr)
    {
        title = "";
    }
    cout<<"=========================="<<endl;
    cout<<"      "<<title<<endl; 
    cout<<"=========================="<<endl;  
}


void clearScreen()
{
    system("cls");
}