#include "MainWindow.h"
#include <QString>
#include <QMessageBox>

MainWindow::MainWindow(Employee* employee, FlightService& flightService,
    TicketService& ticketService, QWidget* parent)
    : QMainWindow(parent),
    currentEmployee(employee),
    flightService(flightService),
    ticketService(ticketService)
{
    ui.setupUi(this);
    ui.flightsTable->setColumnWidth(0, 40);  // ID
    ui.flightsTable->setColumnWidth(1, 100); // Destination
    ui.flightsTable->setColumnWidth(2, 150); // Departure
    ui.flightsTable->setColumnWidth(3, 80);  // Airport
    ui.flightsTable->setColumnWidth(4, 120); // Available Seats
    setWindowTitle(QString("Travel Agency - Logged in as %1")
        .arg(QString::fromStdString(employee->name)));

    ui.flightsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui.flightsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui.flightsTable->horizontalHeader()->setStretchLastSection(true);

    connect(ui.searchButton, &QPushButton::clicked, this, &MainWindow::onSearchClicked);
    connect(ui.showAllButton, &QPushButton::clicked, this, &MainWindow::onShowAllClicked);
    connect(ui.logoutButton, &QPushButton::clicked, this, &MainWindow::onLogoutClicked);
    connect(ui.buyTicketButton, &QPushButton::clicked, this, &MainWindow::onBuyTicketClicked);

    displayFlights(flightService.getAllFlights());
}

MainWindow::~MainWindow() {}

void MainWindow::onSearchClicked() {
    std::string destination = ui.searchInput->text().toStdString();
    if (destination.empty()) {
        displayFlights(flightService.getAllFlights());
        return;
    }
    displayFlights(flightService.searchByDestination(destination));
}

void MainWindow::onShowAllClicked() {
    ui.searchInput->clear();
    displayFlights(flightService.getAllFlights());
}

void MainWindow::onLogoutClicked() {
    parentWidget()->show();
    this->close();
}

void MainWindow::displayFlights(std::vector<Flight> flights) {
    ui.flightsTable->setRowCount(0);
    for (const auto& flight : flights) {
        int row = ui.flightsTable->rowCount();
        ui.flightsTable->insertRow(row);
        ui.flightsTable->setItem(row, 0, new QTableWidgetItem(QString::number(flight.id)));
        ui.flightsTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(flight.destination)));
        ui.flightsTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(flight.departureDateTime)));
        ui.flightsTable->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(flight.airport)));
        ui.flightsTable->setItem(row, 4, new QTableWidgetItem(QString::number(flight.availableSeats)));
    }
}

void MainWindow::onBuyTicketClicked() {
    int row = ui.flightsTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "No selection", "Please select a flight first.");
        return;
    }

    int flightId = ui.flightsTable->item(row, 0)->text().toInt();
    auto flights = flightService.getAllFlights();
    Flight* selected = nullptr;
    for (auto& f : flights)
        if (f.id == flightId) { selected = &f; break; }

    if (selected) {
        BuyTicketWindow* buyWindow = new BuyTicketWindow(*selected, ticketService, this);
        buyWindow->show();
    }
}