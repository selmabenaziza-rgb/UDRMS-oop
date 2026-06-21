#include "MainWindow.h"
#include "ui_MainWindow.h"
#include "SingleRoom.h"
#include "DoubleRoom.h"
#include "SharedRoom.h"
#include <QMessageBox>
#include <QHeaderView>
#include <QStatusBar>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), university("ENSIA")
{
    ui->setupUi(this);
    ui->studentTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->studentTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->studentTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    connect(ui->addStudentBtn,      &QPushButton::clicked, this, &MainWindow::onAddStudent);
    connect(ui->removeStudentBtn,   &QPushButton::clicked, this, &MainWindow::onRemoveStudent);
    connect(ui->assignStudentBtn,   &QPushButton::clicked, this, &MainWindow::onAssignStudent);
    connect(ui->unassignStudentBtn, &QPushButton::clicked, this, &MainWindow::onUnassignStudent);
    connect(ui->assignDormCombo,    &QComboBox::currentIndexChanged, this, &MainWindow::onAssignDormChanged);

    connect(ui->addDormitoryBtn, &QPushButton::clicked, this, &MainWindow::onAddDormitory);
    connect(ui->addRoomBtn,      &QPushButton::clicked, this, &MainWindow::onAddRoom);
    connect(ui->roomTypeCombo,   &QComboBox::currentIndexChanged, this, &MainWindow::onRoomTypeChanged);
    connect(ui->dormSelectCombo, &QComboBox::currentIndexChanged, this, &MainWindow::onDormSelected);

    connect(ui->setMenuBtn,          &QPushButton::clicked, this, &MainWindow::onSetMenu);
    connect(ui->restaurantDormCombo, &QComboBox::currentIndexChanged, this, &MainWindow::onRestaurantDormSelected);

    connect(ui->tabWidget, &QTabWidget::currentChanged, this, &MainWindow::onTabChanged);

    statusBar()->showMessage("Welcome to UDRMS");

    Dormitory* d1 = university.addDormitory("Dormitory A");
    d1->addRoom(new SingleRoom(101));
    d1->addRoom(new DoubleRoom(102));
    d1->addRoom(new SharedRoom(103, 4));
    d1->getRestaurant().setBreakfastMenu("Bread, eggs, tea");
    d1->getRestaurant().setLunchMenu("Rice with vegetables");
    d1->getRestaurant().setDinnerMenu("Soup and bread");

    Dormitory* d2 = university.addDormitory("Dormitory B");
    d2->addRoom(new SingleRoom(201));
    d2->addRoom(new SharedRoom(202, 3));

    university.addStudent("Student1", "1st Year");
    university.addStudent("Student2", "1st Year");
    university.addStudent("Student3", "2nd Year");

    populateDormCombos();
    refreshStudentTable();
    refreshDormitoryView();
    refreshRestaurantView();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::onRoomTypeChanged(int index) {
    ui->sharedCapSpin->setVisible(index == 2);
}

void MainWindow::onDormSelected(int) { refreshDormitoryView(); }

void MainWindow::onAssignDormChanged(int) {
    int dormId = ui->assignDormCombo->currentData().toInt();
    populateRoomCombo(dormId);
}

void MainWindow::onTabChanged(int index) {
    if (index == 3) refreshOverview();
}

void MainWindow::setStatus(const QString& msg) { statusBar()->showMessage(msg, 4000); }

void MainWindow::populateDormCombos() {
    ui->assignDormCombo->clear();
    ui->dormSelectCombo->clear();
    ui->restaurantDormCombo->clear();
    for (Dormitory* d : university.getDormitories()) {
        QString label = QString::fromStdString(d->getName());
        ui->assignDormCombo->addItem(label, d->getId());
        ui->dormSelectCombo->addItem(label, d->getId());
        ui->restaurantDormCombo->addItem(label, d->getId());
    }
    if (ui->assignDormCombo->count() > 0)
        populateRoomCombo(ui->assignDormCombo->currentData().toInt());
}

void MainWindow::populateRoomCombo(int dormId) {
    ui->assignRoomCombo->clear();
    Dormitory* d = university.findDormitory(dormId);
    if (!d) return;
    for (Room* r : d->getRooms()) {
        QString label = QString("Room %1  [%2/%3]")
            .arg(r->getRoomNumber()).arg(r->getOccupancy()).arg(r->getCapacity());
        ui->assignRoomCombo->addItem(label, r->getRoomNumber());
    }
}

void MainWindow::onAddStudent() {
    QString name = ui->studentNameEdit->text().trimmed();
    QString year = ui->studentYearEdit->text().trimmed();
    if (name.isEmpty() || year.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Please enter both name and academic year.");
        return;
    }
    try {
        university.addStudent(name.toStdString(), year.toStdString());
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Error", e.what());
        return;
    }
    ui->studentNameEdit->clear();
    ui->studentYearEdit->clear();
    refreshStudentTable();
    setStatus("Student added.");
}

void MainWindow::onRemoveStudent() {
    int row = ui->studentTable->currentRow();
    if (row < 0) { setStatus("Select a student first."); return; }
    int studentId = ui->studentTable->item(row, 0)->text().toInt();
    university.removeStudent(studentId);
    refreshStudentTable();
    refreshDormitoryView();
    populateRoomCombo(ui->assignDormCombo->currentData().toInt());
    setStatus("Student removed.");
}

void MainWindow::onAssignStudent() {
    int row = ui->studentTable->currentRow();
    if (row < 0) { setStatus("Select a student first."); return; }
    if (ui->assignRoomCombo->count() == 0) { setStatus("This dormitory has no rooms."); return; }
    int studentId = ui->studentTable->item(row, 0)->text().toInt();
    int dormId    = ui->assignDormCombo->currentData().toInt();
    int roomNum   = ui->assignRoomCombo->currentData().toInt();

    if (!university.assignStudentToRoom(studentId, dormId, roomNum)) {
        QMessageBox::warning(this, "Error", "Could not assign student - room may be full.");
        return;
    }
    refreshStudentTable();
    refreshDormitoryView();
    populateRoomCombo(dormId);
    setStatus("Student assigned successfully.");
}

void MainWindow::onUnassignStudent() {
    int row = ui->studentTable->currentRow();
    if (row < 0) { setStatus("Select a student first."); return; }
    int studentId = ui->studentTable->item(row, 0)->text().toInt();
    university.removeStudentFromRoom(studentId);
    refreshStudentTable();
    refreshDormitoryView();
    populateRoomCombo(ui->assignDormCombo->currentData().toInt());
    setStatus("Student unassigned.");
}

void MainWindow::refreshStudentTable() {
    ui->studentTable->setRowCount(0);
    for (const auto& s : university.getStudents()) {
        int row = ui->studentTable->rowCount();
        ui->studentTable->insertRow(row);
        ui->studentTable->setItem(row, 0, new QTableWidgetItem(QString::number(s.getId())));
        ui->studentTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(s.getFullName())));
        ui->studentTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(s.getAcademicYear())));
        if (s.isAssigned()) {
            Dormitory* d = university.findDormitory(s.getDormitoryId());
            ui->studentTable->setItem(row, 3, new QTableWidgetItem(d ? QString::fromStdString(d->getName()) : "?"));
            ui->studentTable->setItem(row, 4, new QTableWidgetItem(QString::number(s.getRoomNumber())));
        } else {
            ui->studentTable->setItem(row, 3, new QTableWidgetItem("-"));
            ui->studentTable->setItem(row, 4, new QTableWidgetItem("-"));
        }
    }
}

void MainWindow::onAddDormitory() {
    QString name = ui->dormNameEdit->text().trimmed();
    if (name.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Please enter a dormitory name.");
        return;
    }
    university.addDormitory(name.toStdString());
    ui->dormNameEdit->clear();
    populateDormCombos();
    refreshDormitoryView();
    setStatus("Dormitory added.");
}

void MainWindow::onAddRoom() {
    int dormId  = ui->dormSelectCombo->currentData().toInt();
    Dormitory* d = university.findDormitory(dormId);
    if (!d) { setStatus("No dormitory selected."); return; }

    int roomNum = ui->roomNumSpin->value();
    if (d->findRoom(roomNum)) {
        QMessageBox::warning(this, "Error", "A room with this number already exists.");
        return;
    }

    try {
        int type = ui->roomTypeCombo->currentIndex();
        if (type == 0) d->addRoom(new SingleRoom(roomNum));
        else if (type == 1) d->addRoom(new DoubleRoom(roomNum));
        else d->addRoom(new SharedRoom(roomNum, ui->sharedCapSpin->value()));
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Error", e.what());
        return;
    }

    refreshDormitoryView();
    populateRoomCombo(dormId);
    setStatus(QString("Room %1 added.").arg(roomNum));
}

void MainWindow::refreshDormitoryView() {
    ui->roomList->clear();
    int dormId = ui->dormSelectCombo->currentData().toInt();
    Dormitory* d = university.findDormitory(dormId);
    if (!d) { ui->dormStatsLabel->setText("-"); return; }

    ui->dormStatsLabel->setText(QString("Occupancy: %1 / %2")
        .arg(d->getTotalOccupancy()).arg(d->getTotalCapacity()));

    for (Room* r : d->getRooms()) {
        QString status = r->isFull() ? "FULL" : "OPEN";
        QString label = QString("Room %1  [%2/%3]  %4")
            .arg(r->getRoomNumber()).arg(r->getOccupancy()).arg(r->getCapacity()).arg(status);
        ui->roomList->addItem(label);
    }
}

void MainWindow::onSetMenu() {
    int dormId = ui->restaurantDormCombo->currentData().toInt();
    Dormitory* d = university.findDormitory(dormId);
    if (!d) return;
    d->getRestaurant().setBreakfastMenu(ui->breakfastEdit->text().toStdString());
    d->getRestaurant().setLunchMenu(ui->lunchEdit->text().toStdString());
    d->getRestaurant().setDinnerMenu(ui->dinnerEdit->text().toStdString());
    refreshRestaurantView();
    setStatus("Menu updated.");
}

void MainWindow::onRestaurantDormSelected(int) { refreshRestaurantView(); }

void MainWindow::refreshRestaurantView() {
    int dormId = ui->restaurantDormCombo->currentData().toInt();
    Dormitory* d = university.findDormitory(dormId);
    if (!d) { ui->menuDisplay->clear(); return; }

    Restaurant& r = d->getRestaurant();
    QString text = QString("%1 - Today's Menu\n\nBreakfast: %2\nLunch: %3\nDinner: %4")
        .arg(QString::fromStdString(d->getName()))
        .arg(QString::fromStdString(r.getBreakfastMenu()))
        .arg(QString::fromStdString(r.getLunchMenu()))
        .arg(QString::fromStdString(r.getDinnerMenu()));
    ui->menuDisplay->setPlainText(text);

    ui->breakfastEdit->setText(QString::fromStdString(r.getBreakfastMenu()));
    ui->lunchEdit->setText(QString::fromStdString(r.getLunchMenu()));
    ui->dinnerEdit->setText(QString::fromStdString(r.getDinnerMenu()));
}

void MainWindow::refreshOverview() {
    QString txt;
    txt += QString("ENSIA\nDormitories: %1   Students: %2\n\n")
        .arg(university.getDormitories().size()).arg(university.getStudents().size());

    txt += "Dormitories:\n";
    for (Dormitory* d : university.getDormitories()) {
        txt += QString("%1   [Occupancy %2/%3]\n")
            .arg(QString::fromStdString(d->getName())).arg(d->getTotalOccupancy()).arg(d->getTotalCapacity());
        for (Room* r : d->getRooms()) {
            txt += QString("    Room %1  [%2/%3]  %4\n")
                .arg(r->getRoomNumber()).arg(r->getOccupancy()).arg(r->getCapacity())
                .arg(r->isFull() ? "FULL" : "OPEN");
        }
    }

    txt += "\nStudents:\n";
    for (const auto& s : university.getStudents()) {
        txt += QString::fromStdString(s.getFullName()) + " - " + QString::fromStdString(s.getAcademicYear());
        if (s.isAssigned()) {
            Dormitory* d = university.findDormitory(s.getDormitoryId());
            txt += QString("  ->  %1, Room %2\n").arg(d ? QString::fromStdString(d->getName()) : "?").arg(s.getRoomNumber());
        } else {
            txt += "  ->  Unassigned\n";
        }
    }

    ui->overviewDisplay->setPlainText(txt);
}
