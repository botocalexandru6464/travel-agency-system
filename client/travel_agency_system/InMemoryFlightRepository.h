#pragma once
#include "IFlightRepository.h"
#include <algorithm>

class InMemoryFlightRepository : public IFlightRepository {
private:
    std::vector<Flight> flights;

public:
    InMemoryFlightRepository() {
        flights.push_back(Flight(1, "Paris", "2024-03-20T10:30:00", "CDG", 150, 150));
        flights.push_back(Flight(2, "Paris", "2024-03-20T18:45:00", "ORY", 120, 120));
        flights.push_back(Flight(3, "London", "2024-03-21T09:15:00", "LHR", 200, 200));
        flights.push_back(Flight(4, "Tokyo", "2024-03-22T14:20:00", "NRT", 180, 180));
    }

    std::vector<Flight> findAll() override {
        return flights;
    }

    std::vector<Flight> findByDestination(const std::string& destination) override {
        std::vector<Flight> result;
        for (auto& f : flights)
            if (f.destination == destination)
                result.push_back(f);
        return result;
    }

    std::vector<Flight> findAllWithAvailableSeats() override {
        std::vector<Flight> result;
        for (auto& f : flights)
            if (f.availableSeats > 0)
                result.push_back(f);
        return result;
    }

    bool updateAvailableSeats(int flightId, int seatsToSubtract) override {
        for (auto& f : flights) {
            if (f.id == flightId) {
                if (f.availableSeats < seatsToSubtract) return false;
                f.availableSeats -= seatsToSubtract;
                return true;
            }
        }
        return false;
    }
};