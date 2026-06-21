#ifndef SINGLEROOM_H
#define SINGLEROOM_H

#include "Room.h"

class SingleRoom : public Room {
public:
    SingleRoom(int roomNumber);

    virtual bool isFull() const override;
};

#endif
