#include "BuyTicketWindow.h"
#include <QInputDialog>
#include <QMessageBox>

BuyTicketWindow::BuyTicketWindow(Flight flight, TicketService& ticketService, QWidget* parent)
    : QMainWindow(parent),
    currentFlight(flight),
    ticketService(ticketService)
{
    ui.setupUi(this);
    setWindowTitle("Buy Ticket");

    ui.flightInfoLabel->setText(QString("%1 - %2 - %3")
        .arg(QString::fromStdString(flight.destination))
        .arg(QString::fromStdString(flight.airport))
        .arg(QString::fromStdString(flight.departureDateTime)));

    ui.availableSeatsLabel->setText(QString("Available seats: %1")
        .arg(flight.availableSeats));

    ui.numberOfSeatsInput->setMinimum(1);
    ui.numberOfSeatsInput->setMaximum(flight.availableSeats);

    ui.statusLabel->setWordWrap(true);

    connect(ui.addTouristButton, &QPushButton::clicked, this, &BuyTicketWindow::onAddTouristClicked);
    connect(ui.buyTicketButton, &QPushButton::clicked, this, &BuyTicketWindow::onBuyTicketClicked);
}

BuyTicketWindow::~BuyTicketWindow() {}

void BuyTicketWindow::onAddTouristClicked() {
    bool ok;
    QString name = QInputDialog::getText(this, "Add Tourist", "Tourist name:",
        QLineEdit::Normal, "", &ok);
    if (ok && !name.isEmpty()) {
        Tourist t(0, 0, name.toStdString());
        tourists.push_back(t);
        ui.touristsList->addItem(name);
    }
}

void BuyTicketWindow::onBuyTicketClicked() {
    std::string customerName = ui.customerNameInput->text().toStdString();
    std::string customerAddress = ui.customerAddressInput->text().toStdString();
    int numberOfSeats = ui.numberOfSeatsInput->value();

    if (customerName.empty() || customerAddress.empty()) {
        ui.statusLabel->setStyleSheet("color: red;");
        ui.statusLabel->setText("Please fill in all fields.");
        return;
    }

    if ((int)tourists.size() != numberOfSeats) {
        ui.statusLabel->setStyleSheet("color: red;");
        ui.statusLabel->setText(QString("Please add exactly %1 tourist(s).")
            .arg(numberOfSeats).toStdString().c_str());
        return;
    }

    Ticket ticket(0, currentFlight.id, customerName, customerAddress, numberOfSeats, "2024-03-20");
    ticket.tourists.clear();
    for (auto& t : tourists)
        ticket.tourists.push_back(&t);

    Ticket* result = ticketService.buyTicket(ticket);

    if (result) {
        ui.statusLabel->setStyleSheet("color: green;");
        ui.statusLabel->setText(QString("Ticket purchased! ID: %1").arg(result->id));
        ui.buyTicketButton->setEnabled(false);
    }
    else {
        ui.statusLabel->setStyleSheet("color: red;");
        ui.statusLabel->setText("Purchase failed - not enough seats.");
    }
}