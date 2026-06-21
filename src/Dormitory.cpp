#include "Dormitory.h"

Dormitory::Dormitory(int id, const std::string &name)
    : id(id), name(name) {}

Dormitory::~Dormitory()
{
    for (int i = 0; i < (int)rooms.size(); i++)
    {
        delete rooms[i];
    }
}

void Dormitory::addRoom(Room *room)
{
    rooms.push_back(room);
}

bool Dormitory::removeRoom(int roomNumber)
{
    for (int i = 0; i < (int)rooms.size(); i++)
    {
        if (rooms[i]->getRoomNumber() == roomNumber)
        {
            if (rooms[i]->getOccupancy() > 0)
                return false; // refuse if occupied
            delete rooms[i];
            rooms.erase(rooms.begin() + i);
            return true;
        }
    }
    return false;
}

bool Dormitory::addStudentToRoom(int studentId, int roomNumber)
{
    Room *room = findRoom(roomNumber);
    if (!room)
        return false;
    return room->addStudent(studentId);
}

bool Dormitory::removeStudentFromRoom(int studentId, int roomNumber)
{
    Room *room = findRoom(roomNumber);
    if (!room)
        return false;
    return room->removeStudent(studentId);
}

Room *Dormitory::findRoom(int roomNumber)
{
    for (int i = 0; i < (int)rooms.size(); i++)
    {
        if (rooms[i]->getRoomNumber() == roomNumber)
            return rooms[i];
    }
    return nullptr;
}

const std::vector<Room *> &Dormitory::getRooms() const { return rooms; }

int Dormitory::getId() const { return id; }
std::string Dormitory::getName() const { return name; }

int Dormitory::getTotalCapacity() const
{
    int total = 0;
    for (int i = 0; i < (int)rooms.size(); i++)
        total += rooms[i]->getCapacity();
    return total;
}

int Dormitory::getTotalOccupancy() const
{
    int total = 0;
    for (int i = 0; i < (int)rooms.size(); i++)
        total += rooms[i]->getOccupancy();
    return total;
}

Restaurant &Dormitory::getRestaurant() { return restaurant; }
