#pragma once
#include <QtWidgets/QMainWindow>
#include "ui_travel_agency_system.h"
#include "EmployeeService.h"
#include "InMemoryEmployeeRepository.h"
#include "FlightService.h"
#include "InMemoryFlightRepository.h"
#include "TicketService.h"
#include "InMemoryTicketRepository.h"

class travel_agency_system : public QMainWindow {
    Q_OBJECT

public:
    travel_agency_system(QWidget* parent = nullptr);
    ~travel_agency_system();

private slots:
    void onLoginClicked();

private:
    Ui::travel_agency_systemClass ui;

    InMemoryEmployeeRepository employeeRepo;
    InMemoryFlightRepository flightRepo;
    InMemoryTicketRepository ticketRepo;

    EmployeeService employeeService;
    FlightService flightService;
    TicketService ticketService;
};