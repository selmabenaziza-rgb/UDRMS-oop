#include "SharedRoom.h"
#include <stdexcept>

SharedRoom::SharedRoom(int roomNumber, int maxCapacity)
    : Room(roomNumber, maxCapacity){
        if(maxCapacity<2) throw std::invalid_argument("Invalid");
        this->maxCapacity=maxCapacity;
}

bool SharedRoom::isFull() const { return getOccupancy() >= maxCapacity; }
