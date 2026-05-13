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

-----

Week 8:
- **Method:** Updated main branch with networking files
- **Changes:** Connected the C++ client to the Python server using sockets and Protocol Buffers
- **Protocol Buffers:**
  - Defined `travel_agency.proto` with message types for all models, requests and responses
  - Auto-generated Python and C++ code from the proto file
  - All client-server communication is serialized using protobuf binary format
- **Python Server (`src/server.py`):**
  - Socket server on port 55555 using Python's `socket` library
  - Handles multiple clients simultaneously using threads
  - Processes requests: `GET_FLIGHTS`, `SEARCH_FLIGHTS`, `LOGIN`, `BUY_TICKET`, `GET_TICKETS`
- **C++ Client (`ServerRepository.h`):**
  - Replaced in-memory repositories with `ServerRepository`
  - Opens a socket connection per request, sends protobuf `Request`, receives protobuf `Response`
- **Added service layer to Python project:**
  - `FlightService`, `TicketService`, `EmployeeService`

-----

Week 9:
- **Method:** Updated main branch with notification files
- **Changes:** Implemented real-time client notifications using a second persistent socket connection
  - Each C++ client opens a second connection on port 55556 (notification port)
  - Server keeps all notification connections open and broadcasts `REFRESH` when a ticket is bought
  - C++ client listens on a background thread using `NotificationListener`
  - Qt signals/slots with `QueuedConnection` safely trigger UI refresh from the background thread
- **Result:** All open client windows automatically update their flight tables when any client buys a ticket

-----

Week 10 (ORM):
- **Method:** Updated main branch with ORM implementation
- **Changes:** Replaced raw SQL flight repository with SQLAlchemy ORM
- **New files:**
  - `src/orm/flight_orm.py` - SQLAlchemy model for Flight entity
  - `src/repository/orm_flight_repository.py` - Flight repository using SQLAlchemy
- **How it works:**
  - `FlightOrm` maps the `flights` table to a Python class using SQLAlchemy's `declarative_base`
  - `OrmFlightRepository` uses SQLAlchemy `Session` to query and update flights instead of raw SQL
  - The server now uses `OrmFlightRepository` instead of `DbFlightRepository` for all flight operations

-----

Week 11 (REST):
- **Method:** Updated main branch with REST API
- **Changes:** Implemented REST services for the Flight entity using Flask
- **New file:** `src/rest_server.py`
- **Endpoints:**
  - `GET /flights` — get all flights
  - `GET /flights/<id>` — get flight by id
  - `POST /flights` — create a new flight (id generated server-side)
  - `PUT /flights/<id>` — update a flight
  - `DELETE /flights/<id>` — delete a flight
- **Tested using:** Postman