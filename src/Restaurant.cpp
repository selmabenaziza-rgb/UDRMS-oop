#include "Restaurant.h"
#include <iostream>

Restaurant::Restaurant()
    : breakfastMenu("Not set"), lunchMenu("Not set"), dinnerMenu("Not set") {}

void Restaurant::displayMenu() const
{
    std::cout << "Breakfast: " << breakfastMenu << "\n";
    std::cout << "Lunch: " << lunchMenu << "\n";
    std::cout << "Dinner: " << dinnerMenu << "\n";
}

std::string Restaurant::getBreakfastMenu() const { return breakfastMenu; }
std::string Restaurant::getLunchMenu() const { return lunchMenu; }
std::string Restaurant::getDinnerMenu() const { return dinnerMenu; }
void Restaurant::setBreakfastMenu(const std::string &menu)
{
    if (menu.empty())
    {
        breakfastMenu = "Not set";
        return;
    }
    breakfastMenu = menu;
}
void Restaurant::setLunchMenu(const std::string &menu)
{
    if (menu.empty())
    {
        lunchMenu = "Not set";
        return;
    }
    lunchMenu = menu;
}
void Restaurant::setDinnerMenu(const std::string &menu)
{
    if (menu.empty())
    {
        dinnerMenu = "Not set";
        return;
    }
    dinnerMenu = menu;
}
