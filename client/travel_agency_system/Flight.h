#pragma once
#include <string>

class Flight {
public:
    int id;
    std::string destination;
    std::string departureDateTime;
    std::string airport;
    int totalSeats;
    int availableSeats;

    Flight(int id, std::string destination, std::string departureDateTime, std::string airport, int totalSeats, int availableSeats)
        : id(id), destination(destination), departureDateTime(departureDateTime), airport(airport), totalSeats(totalSeats), availableSeats(availableSeats) {}
};