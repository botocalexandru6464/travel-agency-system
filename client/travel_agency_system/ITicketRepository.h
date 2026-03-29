#pragma once
#include "Ticket.h"
#include <vector>

class ITicketRepository {
public:
    virtual ~ITicketRepository() = default;
    virtual std::vector<Ticket> findByFlightId(int flightId) = 0;
    virtual Ticket* buy(Ticket ticket) = 0;
};