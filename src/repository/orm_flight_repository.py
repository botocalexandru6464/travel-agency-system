import logging
from datetime import datetime
from sqlalchemy import create_engine
from sqlalchemy.orm import Session
from src.orm.flight_orm import FlightOrm, Base
from src.model.flight import Flight
import configparser

class OrmFlightRepository:
    def __init__(self, config_file='config/database.ini'):
        self.logger = logging.getLogger(__name__)
        config = configparser.ConfigParser()
        config.read(config_file)
        db_name = config.get('database', 'name', fallback='travel_agency.db')
        self.engine = create_engine(f'sqlite:///{db_name}', connect_args={'check_same_thread': False})
        Base.metadata.create_all(self.engine)

    def _to_model(self, orm_flight):
        dt = datetime.fromisoformat(orm_flight.departure_datetime)
        flight = Flight(
            id=orm_flight.id,
            destination=orm_flight.destination,
            departure_date=dt.date(),
            departure_time=dt.time(),
            airport=orm_flight.airport,
            total_seats=orm_flight.total_seats
        )
        flight.available_seats = orm_flight.available_seats
        return flight

    def find_all(self):
        self.logger.info("ORM: Getting all flights")
        with Session(self.engine) as session:
            orm_flights = session.query(FlightOrm).order_by(FlightOrm.departure_datetime).all()
            return [self._to_model(f) for f in orm_flights]

    def find_by_destination(self, destination):
        self.logger.info(f"ORM: Searching flights by destination: {destination}")
        with Session(self.engine) as session:
            orm_flights = session.query(FlightOrm).filter(
                FlightOrm.destination.ilike(f"%{destination}%")
            ).order_by(FlightOrm.departure_datetime).all()
            return [self._to_model(f) for f in orm_flights]

    def find_by_destination_and_date(self, destination, date):
        self.logger.info(f"ORM: Searching flights: {destination} on {date}")
        with Session(self.engine) as session:
            date_str = date.isoformat()
            orm_flights = session.query(FlightOrm).filter(
                FlightOrm.destination == destination,
                FlightOrm.departure_datetime.like(f"{date_str}%")
            ).all()
            return [self._to_model(f) for f in orm_flights]

    def find_all_with_available_seats(self):
        self.logger.info("ORM: Getting all flights with available seats")
        with Session(self.engine) as session:
            orm_flights = session.query(FlightOrm).filter(
                FlightOrm.available_seats > 0
            ).order_by(FlightOrm.departure_datetime).all()
            return [self._to_model(f) for f in orm_flights]

    def update_available_seats(self, flight_id, seats_sold):
        self.logger.info(f"ORM: Updating flight {flight_id}: sold {seats_sold} seats")
        with Session(self.engine) as session:
            flight = session.query(FlightOrm).filter(FlightOrm.id == flight_id).first()
            if flight and flight.available_seats >= seats_sold:
                flight.available_seats -= seats_sold
                session.commit()
                self.logger.info(f"ORM: Flight {flight_id} updated successfully")
                return True
            self.logger.warning(f"ORM: Failed to update flight {flight_id}")
            return False