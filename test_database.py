import logging
from datetime import date, time, datetime
from src.database.connection import DatabaseConnection
from src.repository.db_flight_repository import DbFlightRepository
from src.repository.db_ticket_repository import DbTicketRepository
from src.repository.db_employee_repository import DbEmployeeRepository
from src.utils.logging_config import setup_logging
from src.model.flight import Flight
from src.model.ticket import Ticket
from src.model.tourist import Tourist
from src.model.employee import Employee

def test_flight_repository(flight_repo):
    flights = flight_repo.find_by_destination_and_date("Paris", date(2024, 3, 20))
    print(f"Found {len(flights)} flights to Paris on 2024-03-20")
    for flight in flights:
        print(f"   - {flight.destination} at {flight.departure_time}, {flight.airport}, "f"Available: {flight.available_seats}/{flight.total_seats}")

    available = flight_repo.find_all_with_available_seats()
    print(f"Found {len(available)} flights with available seats")
    for flight in available[:3]:
        print(f"   - {flight.destination} at {flight.departure_time}, "f"Available: {flight.available_seats}")

    if flights:
        flight_id = flights[0].id
        original_seats = flights[0].available_seats
        seats_to_sell = 2
        success = flight_repo.update_available_seats(flight_id, seats_to_sell)
        print(f"Sold {seats_to_sell} seats on flight {flight_id}: {success}")

        updated_flights = flight_repo.find_by_destination_and_date("Paris", date(2024, 3, 20))
        for flight in updated_flights:
            if flight.id == flight_id:
                print(f"Flight {flight_id} now has {flight.available_seats} seats "f"(was {original_seats})")
                break

    return flights[0].id if flights else None

def test_employee_repository(employee_repo):
    employee = employee_repo.find_by_username("alex64")
    if employee:
        print(f"Found employee: {employee.name} (username: {employee.username})")
    else:
        print("Employee not found!")

    auth_result = employee_repo.authenticate("alex64", "password123")
    if auth_result:
        print(f"Authentication successful: {auth_result.name}")
    else:
        print("Authentication failed (should have succeeded)")

    auth_result = employee_repo.authenticate("alex64", "wrongpassword")
    if auth_result:
        print("Authentication succeeded (should have failed!)")
    else:
        print("Authentication failed correctly")

    auth_result = employee_repo.authenticate("nonexistent", "password123")
    if auth_result:
        print("Authentication succeeded (should have failed!)")
    else:
        print("Authentication failed correctly")

def test_ticket_repository(ticket_repo, flight_repo, flight_id):
    if not flight_id:
        print("No flight ID available for ticket test")
        return

    flights = flight_repo.find_by_destination_and_date("Paris", date(2024, 3, 20))
    flight = next((f for f in flights if f.id == flight_id), None)

    if not flight:
        print("Flight not found!")
        return

    print(f"Flight to {flight.destination} has {flight.available_seats} seats available")

    tourists = [
        Tourist(name="John Smith"),
        Tourist(name="Jane Smith"),
        Tourist(name="Baby Smith")
    ]

    ticket = Ticket(
        flight_id=flight_id,
        customer_name="Mr. Smith",
        customer_address="123 Family St, Paris",
        number_of_seats=3
    )
    ticket.tourists = tourists

    print(f"Ticket created for {ticket.customer_name}, {ticket.number_of_seats} seats")
    print(f"Tourists: {[t.name for t in ticket.tourists]}")
    saved_ticket = ticket_repo.buy(ticket)

    if saved_ticket and saved_ticket.id:
        print(f"Ticket purchased successfully! Ticket ID: {saved_ticket.id}")
        print(f"Customer: {saved_ticket.customer_name}")
        print(f"Number of seats: {saved_ticket.number_of_seats}")
    else:
        print("Ticket purchase failed!")
        return

    updated_flights = flight_repo.find_by_destination_and_date("Paris", date(2024, 3, 20))
    updated_flight = next((f for f in updated_flights if f.id == flight_id), None)
    if updated_flight:
        print(f"Flight now has {updated_flight.available_seats} seats available")
        print(f"(Was {flight.available_seats}, sold {ticket.number_of_seats})")
    return saved_ticket

def main():
    setup_logging()
    logger = logging.getLogger(__name__)
    db = DatabaseConnection()
    flight_repo = DbFlightRepository(db)
    ticket_repo = DbTicketRepository(db)
    employee_repo = DbEmployeeRepository(db)

    try:
        flight_id = test_flight_repository(flight_repo)
        test_employee_repository(employee_repo)
        if flight_id:
            test_ticket_repository(ticket_repo, flight_repo, flight_id)
        print("\nAll tests passed!")

    except Exception as e:
        print(f"\nTest failed: {e}")
        logger.error(f"Test failed: {e}", exc_info=True)

    finally:
        db.close_connection()

if __name__ == "__main__":
    main()