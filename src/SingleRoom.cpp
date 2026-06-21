#include "SingleRoom.h"

SingleRoom::SingleRoom(int roomNumber)
    : Room(roomNumber, 1) {}

bool SingleRoom::isFull() const { return getOccupancy() >= 1; }
