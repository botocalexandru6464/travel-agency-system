#pragma once
#include <QMainWindow>
#include "ui_BuyTicketWindow.h"
#include "TicketService.h"
#include "Flight.h"
#include "Tourist.h"

class BuyTicketWindow : public QMainWindow {
    Q_OBJECT

public:
    BuyTicketWindow(Flight flight, TicketService& ticketService, QWidget* parent = nullptr);
    ~BuyTicketWindow();

private slots:
    void onAddTouristClicked();
    void onBuyTicketClicked();

private:
    Ui::BuyTicketWindowClass ui;
    Flight currentFlight;
    TicketService& ticketService;
    std::vector<Tourist> tourists;
};