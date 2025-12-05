#ifndef FUNCTIONS_H
#define FUNCTIONS_H
#include "screen.h" 
#include "keyboard.h"
#include <string>
#include <vector>
#include <iostream>
using namespace std;


// --- High-Level Application Logic Declarations ---

void drawMenu(const std::vector<std::string> &items, int selectedItem);
void showMainMenu();


struct Employee
{
    
    string fname;
    string lname;
    int age;
    string gender;
    
};

#endif // DRAW_H