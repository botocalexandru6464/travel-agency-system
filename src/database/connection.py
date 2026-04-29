import sqlite3
import configparser
import threading
import logging

class DatabaseConnection:
    def __init__(self, config_file='config/database.ini'):
        self.config_file = config_file
        self.connection = None
        self.lock = threading.Lock()

    def get_connection(self):
        if self.connection is None:
            config = configparser.ConfigParser()
            config.read(self.config_file)
            db_name = config.get('database', 'name', fallback='travel_agency.db')
            self.connection = sqlite3.connect(db_name, check_same_thread=False)
            self.connection.row_factory = sqlite3.Row
            self.connection.execute("PRAGMA foreign_keys = ON")
            self._create_tables()
        return self.connection

    def _create_tables(self):
        cursor = self.connection.cursor()
        cursor.execute('''
            CREATE TABLE IF NOT EXISTS flights (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                destination TEXT NOT NULL,
                departure_datetime TEXT NOT NULL,
                airport TEXT NOT NULL,
                total_seats INTEGER NOT NULL,
                available_seats INTEGER NOT NULL
            )
        ''')
        cursor.execute('''
            CREATE TABLE IF NOT EXISTS employees (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                username TEXT UNIQUE NOT NULL,
                password_hash TEXT NOT NULL,
                name TEXT NOT NULL
            )
        ''')
        cursor.execute('''
            CREATE TABLE IF NOT EXISTS tickets (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                flight_id INTEGER NOT NULL,
                customer_name TEXT NOT NULL,
                customer_address TEXT NOT NULL,
                number_of_seats INTEGER NOT NULL,
                purchase_date TEXT NOT NULL,
                FOREIGN KEY (flight_id) REFERENCES flights (id)
            )
        ''')
        cursor.execute('''
            CREATE TABLE IF NOT EXISTS tourists (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                name TEXT NOT NULL,
                ticket_id INTEGER NOT NULL,
                FOREIGN KEY (ticket_id) REFERENCES tickets (id)
            )
        ''')
        self.connection.commit()

    def close_connection(self):
        if self.connection:
            self.connection.close()
            self.connection = None