class TicketService:
    def __init__(self, ticket_repo, flight_repo):
        self.ticket_repo = ticket_repo
        self.flight_repo = flight_repo

    def buy_ticket(self, ticket):
        success = self.flight_repo.update_available_seats(ticket.flight_id, ticket.number_of_seats)
        if not success:
            return None
        return self.ticket_repo.buy(ticket)

    def get_tickets_for_flight(self, flight_id):
        return self.ticket_repo.find_by_flight_id(flight_id)