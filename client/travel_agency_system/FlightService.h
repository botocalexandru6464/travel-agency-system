#pragma once
#include "IFlightRepository.h"
#include <algorithm>

class FlightService {
private:
    IFlightRepository& flightRepo;

public:
    FlightService(IFlightRepository& flightRepo) : flightRepo(flightRepo) {}

    std::vector<Flight> getAllFlights() {
        return flightRepo.findAll();
    }

    std::vector<Flight> searchByDestination(const std::string& destination) {
        std::string destLower = destination;
        std::transform(destLower.begin(), destLower.end(), destLower.begin(), ::tolower);

        std::vector<Flight> result;
        for (auto& f : flightRepo.findAll()) {
            std::string flightDest = f.destination;
            std::transform(flightDest.begin(), flightDest.end(), flightDest.begin(), ::tolower);
            if (flightDest.find(destLower) != std::string::npos)
                result.push_back(f);
        }
        return result;
    }

    std::vector<Flight> getAvailableFlights() {
        return flightRepo.findAllWithAvailableSeats();
    }

    bool sellSeats(int flightId, int seats) {
        return flightRepo.updateAvailableSeats(flightId, seats);
    }
};