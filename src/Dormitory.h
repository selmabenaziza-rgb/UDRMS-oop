#ifndef DORMITORY_H
#define DORMITORY_H

#include "Room.h"
#include "Restaurant.h"
#include <string>
#include <vector>

class Dormitory
{
private:
    int id;
    std::string name;
    Restaurant restaurant;     // composition: one restaurant per dorm
    std::vector<Room *> rooms; // composition: dorm owns its rooms (raw pointers)

public:
    Dormitory(int id, const std::string &name);
    ~Dormitory(); 

    void addRoom(Room *room);
    bool removeRoom(int roomNumber);
    bool addStudentToRoom(int studentId, int roomNumber);
    bool removeStudentFromRoom(int studentId, int roomNumber);

    Room *findRoom(int roomNumber);
    const std::vector<Room *> &getRooms() const;

    int getId() const;
    std::string getName() const;
    int getTotalCapacity() const;
    int getTotalOccupancy() const;

    Restaurant &getRestaurant();
};

#endif // DORMITORY_H
