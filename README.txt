UDRMS - University Dormitory & Restaurant Management System
ENSIA 2025/2026

WHAT THIS IS
A desktop app to manage students, dormitories, rooms, and restaurant menus.
Built in C++ with a Qt GUI.

PROJECT STRUCTURE
UDRMS/
  UDRMS.pro           - build file for Qt Creator
  src/
    main.cpp           - starts the app
    Student.h/.cpp      - student class
    Room.h/.cpp         - abstract base room class
    SingleRoom.h/.cpp   - room, capacity 1
    DoubleRoom.h/.cpp   - room, capacity 2
    SharedRoom.h/.cpp   - room, custom capacity
    Restaurant.h/.cpp   - menu for breakfast/lunch/dinner
    Dormitory.h/.cpp    - holds rooms + a restaurant
    University.h/.cpp   - holds students + dormitories
    MainWindow.h/.cpp   - the GUI

CLASS DESIGN
University has many Students and many Dormitories.
Dormitory has many Rooms and one Restaurant.
Room is abstract. SingleRoom, DoubleRoom, and SharedRoom inherit from it.
Student is linked to a Dormitory and Room by ID, not by pointer.

HOW TO RUN
Option 1 - Qt Creator
  Open UDRMS.pro
  Pick a Qt kit (Qt 5.15+ or Qt 6)
  Press Run

FEATURES
Students tab      - add, remove, assign or unassign a student to a room
Dormitories tab   - add a dormitory, add a room (choose type and number)
Restaurant tab    - view and edit the daily menu per dormitory
Overview tab      - read-only summary of everything

