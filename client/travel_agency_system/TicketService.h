#pragma once
#include "ITicketRepository.h"
#include "IFlightRepository.h"

class TicketService {
private:
    ITicketRepository& ticketRepo;
    IFlightRepository& flightRepo;

public:
    TicketService(ITicketRepository& ticketRepo, IFlightRepository& flightRepo)
        : ticketRepo(ticketRepo), flightRepo(flightRepo) {}

    Ticket* buyTicket(Ticket ticket) {
        bool seatsUpdated = flightRepo.updateAvailableSeats(ticket.flightId, ticket.numberOfSeats);
        if (!seatsUpdated) return nullptr;
        return ticketRepo.buy(ticket);
    }

    std::vector<Ticket> getTicketsForFlight(int flightId) {
        return ticketRepo.findByFlightId(flightId);
    }
};