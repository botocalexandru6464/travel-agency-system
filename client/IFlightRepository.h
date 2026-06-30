#pragma once
#include <vector>
#include <string>
#include "Flight.h"

class IFlightRepository {
public:
    virtual ~IFlightRepository() = default;
    virtual std::vector<Flight> findAll() = 0;
    virtual std::vector<Flight> findByDestination(const std::string& destination) = 0;
    virtual std::vector<Flight> findAllWithAvailableSeats() = 0;
    virtual bool updateAvailableSeats(int flightId, int seatsToSubtract) = 0;
};