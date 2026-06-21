#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <iostream>
#include <stdexcept>

class Student
{
private:
    int id;
    std::string fullName;
    std::string academicYear;
    int dormitoryId; // -1 if not assigned
    int roomNumber;  // -1 if not assigned

public:
    Student(int id, const std::string &fullName, const std::string &academicYear);

    int getId() const;
    std::string getFullName() const;
    std::string getAcademicYear() const;
    int getDormitoryId() const;
    int getRoomNumber() const;
    bool isAssigned() const;

    void setDormitoryId(int dormId);
    void setRoomNumber(int roomNum);
    void unassign();

    friend std::ostream &operator<<(std::ostream &os, const Student &s);
};

#endif 
