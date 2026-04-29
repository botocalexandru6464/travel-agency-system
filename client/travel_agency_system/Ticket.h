#pragma once
#include <string>
#include <vector>

class TouristModel;

class Ticket {
public:
    int id;
    int flightId;
    std::string customerName;
    std::string customerAddress;
    int numberOfSeats;
    std::string purchaseDate;
    std::vector<TouristModel*> tourists;

    Ticket(int id, int flightId, std::string customerName,
        std::string customerAddress, int numberOfSeats, std::string purchaseDate)
        : id(id), flightId(flightId), customerName(customerName),
        customerAddress(customerAddress), numberOfSeats(numberOfSeats),
        purchaseDate(purchaseDate) {
    }
};