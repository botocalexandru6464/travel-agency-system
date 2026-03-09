from datetime import date, time

class Flight:
    def __init__(self, id=None, destination=None, departure_date=None, departure_time=None, airport=None, total_seats=None):
        self.id = id
        self.destination = destination
        self.departure_date = departure_date
        self.departure_time = departure_time
        self.airport = airport
        self.total_seats = total_seats
        self.available_seats = total_seats

    def __repr__(self):
        return f"Flight ({self.destination}, {self.departure_date}, {self.departure_time}, Available: {self.available_seats})"