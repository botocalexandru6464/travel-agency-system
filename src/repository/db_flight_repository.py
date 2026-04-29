import logging
from datetime import datetime
from src.model.flight import Flight
from src.database.connection import DatabaseConnection

class DbFlightRepository:
    def __init__(self, db_connection: DatabaseConnection):
        self.db = db_connection
        self.logger = logging.getLogger(__name__)

    def find_all(self):
        self.logger.info("Getting all flights")
        conn = self.db.get_connection()
        cursor = conn.cursor()
        cursor.execute('SELECT * FROM flights ORDER BY departure_datetime')
        rows = cursor.fetchall()
        flights = []
        for row in rows:
            dt = datetime.fromisoformat(row['departure_datetime'])
            flight = Flight(
                id=row['id'],
                destination=row['destination'],
                departure_date=dt.date(),
                departure_time=dt.time(),
                airport=row['airport'],
                total_seats=row['total_seats']
            )
            flight.available_seats = row['available_seats']
            flights.append(flight)
        self.logger.info(f"Found {len(flights)} flights")
        return flights

    def find_by_destination(self, destination):
        self.logger.info(f"Searching flights by destination: {destination}")
        conn = self.db.get_connection()
        cursor = conn.cursor()
        cursor.execute('''
            SELECT * FROM flights 
            WHERE LOWER(destination) LIKE LOWER(?)
            ORDER BY departure_datetime
        ''', (f"%{destination}%",))
        rows = cursor.fetchall()
        flights = []
        for row in rows:
            dt = datetime.fromisoformat(row['departure_datetime'])
            flight = Flight(
                id=row['id'],
                destination=row['destination'],
                departure_date=dt.date(),
                departure_time=dt.time(),
                airport=row['airport'],
                total_seats=row['total_seats']
            )
            flight.available_seats = row['available_seats']
            flights.append(flight)
        self.logger.info(f"Found {len(flights)} flights")
        return flights

    def find_by_destination_and_date(self, destination, date):
        self.logger.info(f"Searching flights: {destination} on {date}")
        conn = self.db.get_connection()
        cursor = conn.cursor()
        date_str = date.isoformat()
        cursor.execute('''
            SELECT * FROM flights 
            WHERE destination = ? AND departure_datetime LIKE ?
        ''', (destination, f"{date_str}%"))
        rows = cursor.fetchall()
        flights = []
        for row in rows:
            dt = datetime.fromisoformat(row['departure_datetime'])
            flight = Flight(
                id=row['id'],
                destination=row['destination'],
                departure_date=dt.date(),
                departure_time=dt.time(),
                airport=row['airport'],
                total_seats=row['total_seats']
            )
            flight.available_seats = row['available_seats']
            flights.append(flight)
        self.logger.info(f"Found {len(flights)} flights")
        return flights

    def find_all_with_available_seats(self):
        self.logger.info("Getting all flights with available seats")
        conn = self.db.get_connection()
        cursor = conn.cursor()
        cursor.execute('''
            SELECT * FROM flights 
            WHERE available_seats > 0
            ORDER BY departure_datetime
        ''')
        rows = cursor.fetchall()
        flights = []
        for row in rows:
            dt = datetime.fromisoformat(row['departure_datetime'])
            flight = Flight(
                id=row['id'],
                destination=row['destination'],
                departure_date=dt.date(),
                departure_time=dt.time(),
                airport=row['airport'],
                total_seats=row['total_seats']
            )
            flight.available_seats = row['available_seats']
            flights.append(flight)
        self.logger.info(f"Found {len(flights)} flights with seats")
        return flights

    def update_available_seats(self, flight_id, seats_sold):
        self.logger.info(f"Updating flight {flight_id}: sold {seats_sold} seats")
        conn = self.db.get_connection()
        cursor = conn.cursor()
        cursor.execute('''
            UPDATE flights 
            SET available_seats = available_seats - ?
            WHERE id = ? AND available_seats >= ?
        ''', (seats_sold, flight_id, seats_sold))
        success = cursor.rowcount > 0
        conn.commit()
        if success:
            self.logger.info(f"Flight {flight_id} updated successfully")
        else:
            self.logger.warning(f"Failed to update flight {flight_id} - insufficient seats")
        return success