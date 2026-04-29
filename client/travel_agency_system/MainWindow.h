#pragma once
#include <QMainWindow>
#include "ui_MainWindow.h"
#include "ServerRepository.h"
#include "Employee.h"
#include "NotificationListener.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(Employee* employee, ServerRepository& serverRepo, QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onSearchClicked();
    void onShowAllClicked();
    void onLogoutClicked();
    void onBuyTicketClicked();
    void onViewTicketsClicked();

private:
    Ui::MainWindowClass ui;
    Employee* currentEmployee;
    ServerRepository& serverRepo;
    NotificationListener* notificationListener;

    void displayFlights(std::vector<Flight> flights);
};