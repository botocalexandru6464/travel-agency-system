#pragma once
#include <QMainWindow>
#include "ui_BuyTicketWindow.h"
#include "ServerRepository.h"
#include "Flight.h"
#include "TouristModel.h"

class BuyTicketWindow : public QMainWindow {
    Q_OBJECT

public:
    BuyTicketWindow(Flight flight, ServerRepository& serverRepo, QWidget* parent = nullptr);
    ~BuyTicketWindow();

private slots:
    void onAddTouristClicked();
    void onBuyTicketClicked();

private:
    Ui::BuyTicketWindowClass ui;
    Flight currentFlight;
    ServerRepository& serverRepo;
    std::vector<TouristModel> tourists;
};