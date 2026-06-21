#ifndef ROOM_H
#define ROOM_H

#include <vector>
#include <stdexcept>

class Room {
protected:
    int roomNumber;
    int capacity;
    std::vector<int> studentIds;

public:
    Room(int roomNumber, int capacity);
    virtual ~Room() = default;//polymorphism

    bool addStudent(int studentId);
    bool removeStudent(int studentId);
    virtual bool isFull() const = 0; //Room abstract

    int getRoomNumber() const;
    int getCapacity() const;
    int getOccupancy() const;
    const std::vector<int>& getStudentIds() const;
};

#endif
