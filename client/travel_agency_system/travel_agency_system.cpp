#include "travel_agency_system.h"
#include "MainWindow.h"
#include <QMessageBox>

travel_agency_system::travel_agency_system(QWidget* parent)
    : QMainWindow(parent),
    employeeService(employeeRepo),
    flightService(flightRepo),
    ticketService(ticketRepo, flightRepo)
{
    ui.setupUi(this);
    connect(ui.loginButton, &QPushButton::clicked, this, &travel_agency_system::onLoginClicked);
}

travel_agency_system::~travel_agency_system() {}

void travel_agency_system::onLoginClicked() {
    std::string username = ui.usernameInput->text().toStdString();
    std::string password = ui.passwordInput->text().toStdString();

    Employee* employee = employeeService.login(username, password);

    if (employee) {
        ui.errorLabel->setText("");
        MainWindow* mainWindow = new MainWindow(employee, flightService, ticketService, this);
        mainWindow->show();
        this->hide();
    }
    else {
        ui.errorLabel->setStyleSheet("color: red;");
        ui.errorLabel->setText("Invalid username or password.");
    }
}