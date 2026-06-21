#include "Room.h"
#include <stdexcept>


Room::Room(int roomNumber, int capacity){
    if(roomNumber<0 || capacity<0) throw std::invalid_argument("Invalid");
    this->roomNumber=roomNumber;
    this->capacity=capacity;
}

bool Room::addStudent(int studentId) {
    if (isFull()) return false;
    studentIds.push_back(studentId);
    return true;
}

bool Room::removeStudent(int studentId) {
    for (int i = 0; i < (int)studentIds.size(); i++) {
        if (studentIds[i] == studentId) {
            studentIds.erase(studentIds.begin() + i);
            return true;
        }
    }
    return false;
}

int Room::getRoomNumber() const { return roomNumber; }
int Room::getCapacity() const { return capacity; }
int Room::getOccupancy() const { return (int)studentIds.size(); }
const std::vector<int>& Room::getStudentIds() const { return studentIds; }
