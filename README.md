Travel Agency Flight Booking System: client-server application for travel agencies to manage flight ticket bookings.

-----

Week 3:
- **New Branch:** `main`
- **Changes:** Added model classes and repository interfaces in their respective folders
- **Classes:**
  - `Flight.py` - flight information
  - `Ticket.py` - purchased tickets
  - `Employee.py` - system users
  - `Tourist.py` - individual tourists
- Interfaces
  - `FlightRepository` - flight operations
  - `TicketRepository` - ticket purchases  
  - `EmployeeRepository` - user authentication

-----

Week 4:
- **Method:** Updated main branch with new files
- **Changes:** 
  - Implemented repository classes using SQLite
  - Added logging to all repository classes
  - Database configuration from config file
  - Created database connection helper
  - Ran tests on the implemented functionalities