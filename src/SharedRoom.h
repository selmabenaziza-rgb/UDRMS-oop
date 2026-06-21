#ifndef SHAREDROOM_H
#define SHAREDROOM_H

#include "Room.h"

class SharedRoom : public Room {
private:
    int maxCapacity;

public:
    SharedRoom(int roomNumber, int maxCapacity);

    virtual bool isFull() const override;
};

#endif 
