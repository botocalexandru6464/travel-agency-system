import logging
import hashlib
from src.database.connection import DatabaseConnection
from src.utils.logging_config import setup_logging

def add_sample_data():
    setup_logging()
    logger = logging.getLogger(__name__)
    db = DatabaseConnection()

    try:
        conn = db.get_connection()
        cursor = conn.cursor()
        cursor.execute("SELECT COUNT(*) FROM flights")
        if cursor.fetchone()[0] == 0:
            flights = [
                ('Paris', '2024-03-20T10:30:00', 'CDG', 150, 150),
                ('Paris', '2024-03-20T18:45:00', 'ORY', 120, 120),
                ('London', '2024-03-21T09:15:00', 'LHR', 200, 200),
                ('Tokyo', '2024-03-22T14:20:00', 'NRT', 180, 180),
            ]
            cursor.executemany('''
                INSERT INTO flights 
                (destination, departure_datetime, airport, total_seats, available_seats)
                VALUES (?, ?, ?, ?, ?)
            ''', flights)
            logger.info(f"Inserted {len(flights)} flights")
        else:
            logger.info("Flights already exist, skipping")

        password_hash = hashlib.sha256("password123".encode()).hexdigest()
        cursor.execute('''
            INSERT OR IGNORE INTO employees (username, password_hash, name)
            VALUES (?, ?, ?)
        ''', ('alex64', password_hash, 'Alex'))
        if cursor.rowcount > 0:
            logger.info("Inserted employee alex64")
        else:
            logger.info("Employee alex64 already exists, skipping")

        conn.commit()
        logger.info("Sample data loaded successfully")

    except Exception as e:
        logger.error(f"Failed to add sample data: {e}", exc_info=True)
        raise

    finally:
        db.close_connection()

if __name__ == "__main__":
    add_sample_data()