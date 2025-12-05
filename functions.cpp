#include "functions.h"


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
    
    // First Name
    bool validFname = false;
    while(!validFname){
    gotoxy(10, 5);
    std::cout << "                                                                                                            "; // Clear the line
    gotoxy(10, 5);
    setColor(9);
    std::cout << "Enter First Name (Enter to cancel): ";
    setColor(15);
    
    getline(cin, emp.fname);
    
    // If empty, return to menu
    if(emp.fname == ""){
        return;
    }
    
    validFname = true;
    for(char c : emp.fname){
        if(!isalpha(c)){
            validFname = false;
            break;
            }
        }
    }
    

    // Last Name
    bool validLname = false;
    while(!validLname){
        gotoxy(10, 7);
        std::cout << "                                                                                                            "; // Clear the line
        gotoxy(10, 7);
        setColor(9);
        std::cout << "Enter Last Name (Enter to cancel): ";
        setColor(15);
        
        getline(cin, emp.lname);
        
        // If empty, return to menu
        if(emp.lname == ""){
            return;
        }
        
        validLname = true;
        for(char c : emp.lname){
            if(!isalpha(c) && c != ' '){
                validLname = false;
                break;
            }
        }
    }

    // Age
    bool validAge = false;
    while(!validAge){
    gotoxy(10, 9);
    std::cout << "                                                                                                            "; // Clear the line
    gotoxy(10, 9);
    setColor(9);
    std::cout << "Enter Age (Enter to cancel): ";
    setColor(15);
    
    string ageInput;
    getline(cin, ageInput);
    
    // If empty, return to menu
    if(ageInput == ""){
        return;
    }

    // Check if all characters are digits
    validAge = true;
    for(char c : ageInput){
        if(!isdigit(c)){
            validAge = false;
            break;
        }
    }
    if(ageInput[0] == '0'){
        validAge=false;
    }
    // If valid digits, check if age > 0
    if(validAge){
        emp.age = stoi(ageInput);
        if(emp.age <= 0){
            validAge = false;
        }
    }
}
   
    

    // Gender
        gotoxy(10, 11);
        setColor(9);
        std::cout << "Enter Gender(M/F): ";
        setColor(15);
        cin >> emp.gender;
        while(emp.gender != "M" && emp.gender != "F"){
            cin.clear();
            cin.ignore(1000, '\n');
            
            gotoxy(10, 11);
            std::cout << "                                        "; // Clear the line
            gotoxy(10, 11);
            setColor(9);
            std::cout << "Enter Gender(M/F): ";
            setColor(15);
            cin >> emp.gender;
        }

    // Clear the newline left in buffer after the last input
    cin.ignore(1000, '\n');
    
    // Store employee
    employees[employeeCount++] = emp;
    
    // Success message
    gotoxy(10, 13);
    setColor(15);
    std::cout << "Employee added successfully!";
    
    
    
    showCursor(false);  // Hide cursor again
    
}


void displayEmployees(){
    clearScreen();
    showCursor(false);
    
    if(employeeCount == 0){
        gotoxy(10, 5);
        setColor(15);
        std::cout << "No employees to display.";
        gotoxy(10, 7);
        setColor(9);
        std::cout << "(Press Backspace, Home, or End to return)";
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
                gotoxy(10, 15);
                setColor(9);
                std::cout << "(Press Backspace, Home, or End to return)";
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