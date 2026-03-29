#pragma once
#include "ITicketRepository.h"

class InMemoryTicketRepository : public ITicketRepository {
private:
    std::vector<Ticket> tickets;
    int nextId = 1;

public:
    std::vector<Ticket> findByFlightId(int flightId) override {
        std::vector<Ticket> result;
        for (auto& t : tickets)
            if (t.flightId == flightId)
                result.push_back(t);
        return result;
    }

    Ticket* buy(Ticket ticket) override {
        ticket.id = nextId++;
        tickets.push_back(ticket);
        return &tickets.back();
    }
};