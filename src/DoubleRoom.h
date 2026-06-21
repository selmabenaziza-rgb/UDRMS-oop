#ifndef DOUBLEROOM_H
#define DOUBLEROOM_H

#include "Room.h"

class DoubleRoom : public Room {
public:
    DoubleRoom(int roomNumber);

    virtual bool isFull() const override;
};

#endif 
