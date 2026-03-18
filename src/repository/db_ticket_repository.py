import logging
from datetime import datetime
from src.model.ticket import Ticket
from src.model.tourist import Tourist
from src.database.connection import DatabaseConnection

class DbTicketRepository:
    def __init__(self, db_connection: DatabaseConnection):
        self.db = db_connection
        self.logger = logging.getLogger(__name__)

    def buy(self, ticket):
        self.logger.info(f"Purchasing ticket for {ticket.customer_name}")
        conn = self.db.get_connection()
        cursor = conn.cursor()

        try:
            cursor.execute('BEGIN TRANSACTION')
            cursor.execute('''
                INSERT INTO tickets 
                (flight_id, customer_name, customer_address, number_of_seats, purchase_date)
                VALUES (?, ?, ?, ?, ?)
            ''', (ticket.flight_id, ticket.customer_name, ticket.customer_address, ticket.number_of_seats, datetime.now().isoformat()))

            ticket_id = cursor.lastrowid
            ticket.id = ticket_id

            for tourist in ticket.tourists:
                cursor.execute('''
                    INSERT INTO tourists (name, ticket_id)
                    VALUES (?, ?)
                ''', (tourist.name, ticket_id))

            conn.commit()
            self.logger.info(f"Ticket {ticket_id} purchased successfully")

        except Exception as e:
            conn.rollback()
            self.logger.error(f"Error purchasing ticket: {e}")
            raise

        return ticket