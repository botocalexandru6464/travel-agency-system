import logging
import hashlib
from src.model.employee import Employee
from src.database.connection import DatabaseConnection

class DbEmployeeRepository:
    def __init__(self, db_connection: DatabaseConnection):
        self.db = db_connection
        self.logger = logging.getLogger(__name__)

    def find_by_username(self, username):
        self.logger.info(f"Looking up employee: {username}")
        conn = self.db.get_connection()
        cursor = conn.cursor()

        cursor.execute('''
            SELECT * FROM employees WHERE username = ?
        ''', (username,))

        row = cursor.fetchone()
        if row:
            employee = Employee(
                id=row['id'],
                username=row['username'],
                password_hash=row['password_hash'],
                name=row['name']
            )
            self.logger.info(f"Employee found: {username}")
            return employee
        self.logger.warning(f"Employee not found: {username}")
        return None

    def authenticate(self, username, password):
        self.logger.info(f"Authentication attempt for: {username}")
        password_hash = hashlib.sha256(password.encode()).hexdigest()
        employee = self.find_by_username(username)

        if employee and employee.password_hash == password_hash:
            self.logger.info(f"Authentication successful: {username}")
            return employee
        self.logger.warning(f"Authentication failed: {username}")
        return None