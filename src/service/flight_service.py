class FlightService:
    def __init__(self, flight_repo):
        self.flight_repo = flight_repo

    def get_all_flights(self):
        return self.flight_repo.find_all()

    def search_by_destination(self, destination):
        return self.flight_repo.find_by_destination(destination)

    def get_available_flights(self):
        return self.flight_repo.find_all_with_available_seats()