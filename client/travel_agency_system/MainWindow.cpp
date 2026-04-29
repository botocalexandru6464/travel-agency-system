#include "MainWindow.h"
#include "BuyTicketWindow.h"
#include "TicketsWindow.h"
#include <QMessageBox>

MainWindow::MainWindow(Employee* employee, ServerRepository& serverRepo, QWidget* parent)
    : QMainWindow(parent),
    currentEmployee(employee),
    serverRepo(serverRepo)
{
    ui.setupUi(this);
    setWindowTitle(QString("Travel Agency - Logged in as %1")
        .arg(QString::fromStdString(employee->name)));
    ui.flightsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui.flightsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui.flightsTable->horizontalHeader()->setStretchLastSection(true);
    ui.flightsTable->setColumnWidth(0, 40);
    ui.flightsTable->setColumnWidth(1, 100);
    ui.flightsTable->setColumnWidth(2, 150);
    ui.flightsTable->setColumnWidth(3, 80);
    ui.flightsTable->setColumnWidth(4, 120);
    connect(ui.searchButton, &QPushButton::clicked, this, &MainWindow::onSearchClicked);
    connect(ui.showAllButton, &QPushButton::clicked, this, &MainWindow::onShowAllClicked);
    connect(ui.logoutButton, &QPushButton::clicked, this, &MainWindow::onLogoutClicked);
    connect(ui.buyTicketButton, &QPushButton::clicked, this, &MainWindow::onBuyTicketClicked);
    connect(ui.viewTicketsButton, &QPushButton::clicked, this, &MainWindow::onViewTicketsClicked);

    displayFlights(serverRepo.getAllFlights());

    notificationListener = new NotificationListener();
    connect(notificationListener, &NotificationListener::refreshNeeded,
        this, &MainWindow::onShowAllClicked, Qt::QueuedConnection);
    notificationListener->start();
}

MainWindow::~MainWindow() {
    notificationListener->stop();
    delete notificationListener;
}

void MainWindow::onSearchClicked() {
    std::string destination = ui.searchInput->text().toStdString();
    if (destination.empty()) {
        displayFlights(serverRepo.getAllFlights());
        return;
    }
    displayFlights(serverRepo.searchFlights(destination));
}

void MainWindow::onShowAllClicked() {
    ui.searchInput->clear();
    displayFlights(serverRepo.getAllFlights());
}

void MainWindow::onLogoutClicked() {
    parentWidget()->show();
    this->close();
}

void MainWindow::onBuyTicketClicked() {
    int row = ui.flightsTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "No selection", "Please select a flight first.");
        return;
    }

    int flightId = ui.flightsTable->item(row, 0)->text().toInt();
    std::string destination = ui.flightsTable->item(row, 1)->text().toStdString();
    std::string departure = ui.flightsTable->item(row, 2)->text().toStdString();
    std::string airport = ui.flightsTable->item(row, 3)->text().toStdString();
    int availableSeats = ui.flightsTable->item(row, 4)->text().toInt();

    Flight selected(flightId, destination, departure, airport, 0, availableSeats);
    BuyTicketWindow* buyWindow = new BuyTicketWindow(selected, serverRepo, this);
    buyWindow->show();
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

void MainWindow::onViewTicketsClicked() {
    int row = ui.flightsTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "No selection", "Please select a flight first.");
        return;
    }

    int flightId = ui.flightsTable->item(row, 0)->text().toInt();
    std::string destination = ui.flightsTable->item(row, 1)->text().toStdString();
    std::string departure = ui.flightsTable->item(row, 2)->text().toStdString();
    std::string airport = ui.flightsTable->item(row, 3)->text().toStdString();
    int availableSeats = ui.flightsTable->item(row, 4)->text().toInt();

    Flight selected(flightId, destination, departure, airport, 0, availableSeats);
    TicketsWindow* ticketsWindow = new TicketsWindow(selected, serverRepo, this);
    ticketsWindow->show();
}