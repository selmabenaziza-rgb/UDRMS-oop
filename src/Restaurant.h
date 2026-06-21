#ifndef RESTAURANT_H
#define RESTAURANT_H

#include <string>

class Restaurant {
private:
    std::string breakfastMenu;
    std::string lunchMenu;
    std::string dinnerMenu;

public:
    Restaurant();

    void displayMenu() const;

    std::string getBreakfastMenu() const;
    std::string getLunchMenu() const;
    std::string getDinnerMenu() const;
    void setBreakfastMenu(const std::string& menu);
    void setLunchMenu(const std::string& menu);
    void setDinnerMenu(const std::string& menu);
};

#endif
