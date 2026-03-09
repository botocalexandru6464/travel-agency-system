class Ticket:
    def __init__(self, id=None, flight_id=None, customer_name=None, customer_address=None, number_of_seats=None):
        self.id = id
        self.flight_id = flight_id
        self.customer_name = customer_name
        self.customer_address = customer_address
        self.number_of_seats = number_of_seats
        self.tourists = []