#include "DoubleRoom.h"

DoubleRoom::DoubleRoom(int roomNumber)
    : Room(roomNumber, 2) {}

bool DoubleRoom::isFull() const { return getOccupancy() >= 2; }
