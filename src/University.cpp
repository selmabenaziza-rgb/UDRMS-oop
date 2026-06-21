#include "University.h"

University::University(const std::string& name)
    : name(name), nextStudentId(1), nextDormId(1) {}

University::~University() {
    for (int i = 0; i < (int)dormitories.size(); i++) {
        delete dormitories[i];
    }
}

Student* University::addStudent(const std::string& fullName, const std::string& academicYear) {
    students.emplace_back(nextStudentId++, fullName, academicYear);
    return &students.back();
}

bool University::removeStudent(int studentId) {
    removeStudentFromRoom(studentId); // unassign first
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].getId() == studentId) {
            students.erase(students.begin() + i);
            return true;
        }
    }
    return false;
}

Student* University::findStudent(int studentId) {
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].getId() == studentId) return &students[i];
    }
    return nullptr;
}

const std::vector<Student>& University::getStudents() const { return students; }

Dormitory* University::addDormitory(const std::string& name) {
    Dormitory* dorm = new Dormitory(nextDormId++, name);
    dormitories.push_back(dorm);
    return dorm;
}

bool University::removeDormitory(int dormId) {
    // Unassign any students living in this dormitory first
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].getDormitoryId() == dormId) students[i].unassign();
    }

    for (int i = 0; i < (int)dormitories.size(); i++) {
        if (dormitories[i]->getId() == dormId) {
            delete dormitories[i];
            dormitories.erase(dormitories.begin() + i);
            return true;
        }
    }
    return false;
}

Dormitory* University::findDormitory(int dormId) {
    for (int i = 0; i < (int)dormitories.size(); i++) {
        if (dormitories[i]->getId() == dormId) return dormitories[i];
    }
    return nullptr;
}

const std::vector<Dormitory*>& University::getDormitories() const { return dormitories; }

bool University::assignStudentToRoom(int studentId, int dormId, int roomNumber) {
    Student*   student = findStudent(studentId);
    Dormitory* dorm     = findDormitory(dormId);
    if (!student || !dorm) return false;

    if (student->isAssigned()) removeStudentFromRoom(studentId);

    if (!dorm->addStudentToRoom(studentId, roomNumber)) return false;
    student->setDormitoryId(dormId);
    student->setRoomNumber(roomNumber);
    return true;
}

bool University::removeStudentFromRoom(int studentId) {
    Student* student = findStudent(studentId);
    if (!student || !student->isAssigned()) return false;
    Dormitory* dorm = findDormitory(student->getDormitoryId());
    if (dorm) dorm->removeStudentFromRoom(studentId, student->getRoomNumber());
    student->unassign();
    return true;
}
