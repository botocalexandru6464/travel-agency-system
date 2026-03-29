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

-----

Week 6:
- **Method:** Added `client` folder to main branch
- **Changes:** Implemented the client-side application in C++ using Qt Widgets
- **Repository Interfaces + In-Memory Implementations:**
  - `IFlightRepository.h` / `InMemoryFlightRepository.h`
  - `ITicketRepository.h` / `InMemoryTicketRepository.h`
  - `IEmployeeRepository.h` / `InMemoryEmployeeRepository.h`
- **Services:**
  - `FlightService.h` - flight search and seat management
  - `EmployeeService.h` - authentication
  - `TicketService.h` - ticket purchasing
- **UI (Qt Widgets):**
  - `travel_agency_system.ui` - login window
  - `MainWindow.ui` - flight search and listing
  - `BuyTicketWindow.ui` - ticket purchasing with tourist management