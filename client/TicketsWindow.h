#pragma once
#include <QMainWindow>
#include "ui_TicketsWindow.h"
#include "ServerRepository.h"
#include "Flight.h"

class TicketsWindow : public QMainWindow {
    Q_OBJECT

public:
    TicketsWindow(Flight flight, ServerRepository& serverRepo, QWidget* parent = nullptr);
    ~TicketsWindow();

private slots:
    void onCloseClicked();

private:
    Ui::TicketsWindowClass ui;
    Flight currentFlight;
    ServerRepository& serverRepo;

    void loadTickets();
};