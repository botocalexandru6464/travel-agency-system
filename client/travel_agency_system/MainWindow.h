#pragma once
#include <QMainWindow>
#include "ui_MainWindow.h"
#include "FlightService.h"
#include "TicketService.h"
#include "Employee.h"
#include "BuyTicketWindow.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(Employee* employee, FlightService& flightService,
        TicketService& ticketService, QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onSearchClicked();
    void onShowAllClicked();
    void onLogoutClicked();
    void onBuyTicketClicked();

private:
    Ui::MainWindowClass ui;
    Employee* currentEmployee;
    FlightService& flightService;
    TicketService& ticketService;

    void displayFlights(std::vector<Flight> flights);
};