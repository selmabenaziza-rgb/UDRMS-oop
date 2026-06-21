#ifndef UNIVERSITY_H
#define UNIVERSITY_H

#include "Student.h"
#include "Dormitory.h"
#include <string>
#include <vector>

class University {
private:
    std::string name;
    std::vector<Student> students;
    std::vector<Dormitory*> dormitories; 
    int nextStudentId;
    int nextDormId;

public:
    explicit University(const std::string& name);
    ~University(); // deletes every Dormitory* it owns

    // Student management
    Student*  addStudent(const std::string& fullName, const std::string& academicYear);
    bool      removeStudent(int studentId);
    Student*  findStudent(int studentId);
    const std::vector<Student>& getStudents() const;

    // Dormitory management
    Dormitory* addDormitory(const std::string& name);
    bool       removeDormitory(int dormId);
    Dormitory* findDormitory(int dormId);
    const std::vector<Dormitory*>& getDormitories() const;

    // Assignment
    bool assignStudentToRoom(int studentId, int dormId, int roomNumber);
    bool removeStudentFromRoom(int studentId);
};

#endif 