#include "TicketsWindow.h"

TicketsWindow::TicketsWindow(Flight flight, ServerRepository& serverRepo, QWidget* parent)
    : QMainWindow(parent),
    currentFlight(flight),
    serverRepo(serverRepo)
{
    ui.setupUi(this);
    setWindowTitle("Tickets");

    ui.flightInfoLabel->setText(QString("%1 - %2 - %3")
        .arg(QString::fromStdString(flight.destination))
        .arg(QString::fromStdString(flight.airport))
        .arg(QString::fromStdString(flight.departureDateTime)));

    ui.ticketsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui.ticketsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui.ticketsTable->horizontalHeader()->setStretchLastSection(true);
    ui.ticketsTable->setColumnWidth(0, 40);
    ui.ticketsTable->setColumnWidth(1, 150);
    ui.ticketsTable->setColumnWidth(2, 150);
    ui.ticketsTable->setColumnWidth(3, 60);

    connect(ui.closeButton, &QPushButton::clicked, this, &TicketsWindow::onCloseClicked);

    loadTickets();
}

TicketsWindow::~TicketsWindow() {}

void TicketsWindow::onCloseClicked() {
    this->close();
}

void TicketsWindow::loadTickets() {
    auto tickets = serverRepo.getTicketsForFlight(currentFlight.id);
    ui.ticketsTable->setRowCount(0);
    for (const auto& ticket : tickets) {
        int row = ui.ticketsTable->rowCount();
        ui.ticketsTable->insertRow(row);
        ui.ticketsTable->setItem(row, 0, new QTableWidgetItem(QString::number(ticket.id)));
        ui.ticketsTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(ticket.customerName)));
        ui.ticketsTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(ticket.customerAddress)));
        ui.ticketsTable->setItem(row, 3, new QTableWidgetItem(QString::number(ticket.numberOfSeats)));
    }
}