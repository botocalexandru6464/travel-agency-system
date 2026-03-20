from abc import ABC, abstractmethod

class FlightRepository(ABC):
    @abstractmethod
    def find_by_destination_and_date(self, destination, date):
        pass

    @abstractmethod
    def find_all_with_available_seats(self):
        pass

    @abstractmethod
    def update_available_seats(self, flight_id, seats_sold):
        pass

class TicketRepository(ABC):
    @abstractmethod
    def buy(self, ticket):
        pass

class EmployeeRepository(ABC):
    @abstractmethod
    def find_by_username(self, username):
        pass

    @abstractmethod
    def authenticate(self, username, password):
        pass