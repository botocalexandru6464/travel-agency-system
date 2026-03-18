import sqlite3
import hashlib
from datetime import date, time, datetime

def add_sample_data():
    conn = sqlite3.connect('travel_agency.db')
    cursor = conn.cursor()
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

    password_hash = hashlib.sha256("password123".encode()).hexdigest()
    cursor.execute('''
        INSERT INTO employees (username, password_hash, name)
        VALUES (?, ?, ?)
    ''', ('alex64', password_hash, 'Alex'))

    conn.commit()
    conn.close()

if __name__ == "__main__":
    add_sample_data()