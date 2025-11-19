#include "functions.h"
#include <iostream>
#include <vector>
#include <string>

#ifdef _WIN32
#include <windows.h> // For Windows API
#include <conio.h>   // For _getch()
#else
#include <unistd.h>  // For POSIX systems
#include <termios.h> // For terminal settings
#endif
using namespace std;
static Employee employees[150];
static int employeeCount = 0;

void addEmployee(){
    clearScreen();
    showCursor(true);  // Show cursor for input
    
    if(employeeCount >= 150){
        gotoxy(10, 5);
        setColor(15);
        std::cout << "Employee list is full!";
        gotoxy(10, 7);
        std::cout << "(Press any key to return)";
        showCursor(false);
        readKey();
        return;
    }
    
    Employee emp;
    
    // Title
    gotoxy(10, 3);
    setColor(15);
    std::cout << "=== Add New Employee ===";
    
    // First Name
    gotoxy(10, 5);
    setColor(9);
    std::cout << "Enter First Name: ";
    setColor(15);
    cin >> emp.fname;
    
    // Last Name
    gotoxy(10, 7);
    setColor(9);
    std::cout << "Enter Last Name: ";
    setColor(15);
    cin >> emp.lname;
    
    // Age
    gotoxy(10, 9);
    setColor(9);
    std::cout << "Enter Age: ";
    setColor(15);
    cin >> emp.age;
    
    // Gender
    gotoxy(10, 11);
    setColor(9);
    std::cout << "Enter Gender: ";
    setColor(15);
    cin >> emp.gender;
    
    // Clear the newline left in buffer after the last input
    cin.ignore(1000, '\n');
    
    // Store employee
    employees[employeeCount++] = emp;
    
    // Success message
    gotoxy(10, 13);
    setColor(15);
    std::cout << "Employee added successfully!";
    
    gotoxy(10, 15);
    setColor(9);
    std::cout << "(Press Backspace, Home, or End to return)";
    
    showCursor(false);  // Hide cursor again
    
    
}

/*
void displayEmployees(){
    clearScreen();
    showCursor(false);
    
    if(employeeCount == 0){
        gotoxy(10, 5);
        setColor(15);
        std::cout << "No employees to display.";
        gotoxy(10, 7);
        setColor(9);
        // cout << "(Press any key to return)";
        //readKey();
        return;
    }
    
    gotoxy(5, 3);
    setColor(15);
    std::cout << "=== Employee List ===";
    
    int startY = 5;
    for(int i = 0; i < employeeCount; ++i){
        gotoxy(5, startY + i * 2);
        setColor(9);
        cout << i + 1 << ". " << employees[i].fname << " " << employees[i].lname << ", Age: " << employees[i].age << ", Gender: " << employees[i].gender; 
    }

}
*/

void displayEmployees(){
    clearScreen();
    showCursor(false);
    
    if(employeeCount == 0){
        gotoxy(10, 5);
        setColor(15);
        std::cout << "No employees to display.";
        gotoxy(10, 7);
        return;
    }
    
    // Title
    gotoxy(10, 3);
    setColor(15);
    std::cout << "=== Employee List (" << employeeCount << " Total) ===";
    
    // Table Header
    gotoxy(5, 5);
    setColor(15);
    std::cout << "No.";
    gotoxy(12, 5);
    std::cout << "First Name";
    gotoxy(28, 5);
    std::cout << "Last Name";
    gotoxy(44, 5);
    std::cout << "Age";
    gotoxy(52, 5);
    std::cout << "Gender";
    
    // Header separator line
    gotoxy(5, 6);
    setColor(9);
    std::cout << "----------------------------------------------------------------";
    
    // Display each employee
    int startY = 7;
    for(int i = 0; i < employeeCount; ++i){
        int currentY = startY + i;
        
        // Number
        gotoxy(5, currentY);
        setColor(9);
        cout << i + 1 << ".";
        
        // First Name
        gotoxy(12, currentY);
        setColor(15);
        cout << employees[i].fname;
        
        // Last Name
        gotoxy(28, currentY);
        cout << employees[i].lname;
        
        // Age
        gotoxy(44, currentY);
        cout << employees[i].age;
        
        // Gender
        gotoxy(52, currentY);
        cout << employees[i].gender;
    }
    
    // Footer
    gotoxy(10, startY + employeeCount + 2);
    setColor(9);
    std::cout << "(Press Backspace, Home, or End to return)";
    
    //handlePageInput();
}


// --- Low-Level Function Implementations ---

void showCursor(bool visible)
{
#ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = visible;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
#else
    std::cout << (visible ? "\033[?25h" : "\033[?25l") << std::flush;
#endif
}

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    std::cout << "\033[2J\033[H" << std::flush;
#endif
}

void gotoxy(int x, int y)
{
#ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD CursorPosition;
    CursorPosition.X = x;
    CursorPosition.Y = y;
    SetConsoleCursorPosition(hConsole, CursorPosition);
#else
    std::cout << "\033[" << y + 1 << ";" << x + 1 << "H" << std::flush;
#endif
}

void setColor(int color)
{
#ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
#else
    switch (color)
    {
    case 9:
        std::cout << "\033[94m";
        break;
    case 15:
        std::cout << "\033[97m";
        break;
    default:
        std::cout << "\033[0m";
        break;
    }
    std::cout << std::flush;
#endif
}

int readKey()
{
#ifdef _WIN32
    return _getch();
#else
    int ch;
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
#endif
}

// --- Implementation of the sub-page input handler ---
void handlePageInput()
{
    while (true)
    {
        int key = readKey();

        // --- FIX IS HERE: Check for Backspace OR Delete key ---
        // This makes it work on all Linux terminals.
        if (key == KEY_BACKSPACE || key == KEY_DELETE)
        {
            return;
        }

#ifdef _WIN32
        if (key == 224 || key == 0)
        {
            key = readKey();
            if (key == KEY_HOME || key == KEY_END)
            {
                return;
            }
        }
#else
        if (key == 27)
        {
            if (readKey() == '[')
            {
                key = readKey();
                if (key == KEY_HOME || key == KEY_END || key == '1' || key == '4')
                {
                    if (key == '1' || key == '4')
                        readKey();
                    return;
                }
            }
        }
#endif
    }
}

// --- High-Level Logic Implementation ---

void drawMenu(const std::vector<std::string> &items, int selectedItem)
{
    int startY = 5;
    int startX = 25;

    for (int i = 0; i < items.size(); ++i)
    {
        gotoxy(startX, startY + i * 2);

        if (i == selectedItem)
        {
            setColor(15);
            std::cout << ">> " << items[i] << " <<";
        }
        else
        {
            setColor(9);
            std::cout << "   " << items[i] << "   ";
        }
    }
    gotoxy(0, startY + items.size() * 2 + 2);
    setColor(15);
}

void showMainMenu()
{
    std::vector<std::string> menuItems = {"New", "Display", "Exit"};
    int currentSelection = 0;
    int key = 0;

    while (true)
    {
        clearScreen();
        drawMenu(menuItems, currentSelection);

        key = readKey();

#ifdef _WIN32
        if (key == 224 || key == 0)
        {
            key = readKey();
            switch (key)
            {
            case KEY_UP:
            case KEY_LEFT:
                currentSelection = (currentSelection == 0) ? menuItems.size() - 1 : currentSelection - 1;
                break;
            case KEY_DOWN:
            case KEY_RIGHT:
                currentSelection = (currentSelection == menuItems.size() - 1) ? 0 : currentSelection + 1;
                break;
            case KEY_HOME:
                currentSelection = 0;
                break;
            case KEY_END:
                currentSelection = menuItems.size() - 1;
                break;
            }
        }
#else
        if (key == 27)
        {
            if (readKey() == '[')
            {
                key = readKey();
                switch (key)
                {
                case KEY_UP:
                case KEY_LEFT:
                    currentSelection = (currentSelection == 0) ? menuItems.size() - 1 : currentSelection - 1;
                    break;
                case KEY_DOWN:
                case KEY_RIGHT:
                    currentSelection = (currentSelection == menuItems.size() - 1) ? 0 : currentSelection + 1;
                    break;
                case KEY_HOME:
                case '1':
                    currentSelection = 0;
                    if (key == '1')
                        readKey();
                    break;
                case KEY_END:
                case '4':
                    currentSelection = menuItems.size() - 1;
                    if (key == '4')
                        readKey();
                    break;
                }
            }
        }
#endif

        if (key == KEY_ENTER || key == 10)
        {
            if (currentSelection == 0)
            {
                clearScreen();
                gotoxy(10, 5);
                std::cout << "New";
                addEmployee();
                handlePageInput();
            }
            else if (currentSelection == 1)
            {
                clearScreen();
                gotoxy(10, 5);
                std::cout << "Display";
                displayEmployees();
                handlePageInput();
            }
            else if (currentSelection == 2)
            {
                return;
            }
        }
    }
}