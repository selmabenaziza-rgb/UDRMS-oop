#include "Student.h"

Student::Student(int id, const std::string &fullName, const std::string &academicYear)
      : dormitoryId(-1), roomNumber(-1) {
        if(id<0 || fullName.empty() || academicYear.empty()) throw std::invalid_argument("Invalid");
        this->id=id;
        this->fullName=fullName;
        this->academicYear=academicYear;
      }

int Student::getId() const { return id; }
std::string Student::getFullName() const { return fullName; }
std::string Student::getAcademicYear() const { return academicYear; }
int Student::getDormitoryId() const { return dormitoryId; }
int Student::getRoomNumber() const { return roomNumber; }
bool Student::isAssigned() const { return dormitoryId != -1 && roomNumber != -1; }

void Student::setDormitoryId(int dormId) { dormitoryId = dormId; }
void Student::setRoomNumber(int roomNum) { roomNumber = roomNum; }
void Student::unassign()
{
    dormitoryId = -1;
    roomNumber = -1;
}

std::ostream &operator<<(std::ostream &os, const Student &s)
{
    os << "ID: " << s.id
       << " | Name: " << s.fullName
       << " | Year: " << s.academicYear;
    if (s.isAssigned())
        os << " | Dorm ID: " << s.dormitoryId
           << " | Room: " << s.roomNumber;
    else
        os << " | [Unassigned]";
    return os;
}
