#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "University.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onAddStudent();
    void onRemoveStudent();
    void onAssignStudent();
    void onUnassignStudent();
    void onAssignDormChanged(int index);
    void refreshStudentTable();

    void onAddDormitory();
    void onAddRoom();
    void onRoomTypeChanged(int index);
    void onDormSelected(int index);
    void refreshDormitoryView();

    void onSetMenu();
    void onRestaurantDormSelected(int index);
    void refreshRestaurantView();

    void onTabChanged(int index);
    void refreshOverview();

private:
    Ui::MainWindow* ui;
    University university;

    void populateDormCombos();
    void populateRoomCombo(int dormId);
    void setStatus(const QString& msg);
};

#endif 
