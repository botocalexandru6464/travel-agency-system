import socket
import threading
import logging
from src.utils.logging_config import setup_logging
from src.database.connection import DatabaseConnection
from src.repository.db_flight_repository import DbFlightRepository
from src.repository.db_ticket_repository import DbTicketRepository
from src.repository.db_employee_repository import DbEmployeeRepository
from src.service.flight_service import FlightService
from src.service.ticket_service import TicketService
from src.service.employee_service import EmployeeService
import src.proto.travel_agency_pb2 as pb

HOST = '127.0.0.1'
PORT = 55555
NOTIFICATION_PORT = 55556

class Server:
    def __init__(self):
        setup_logging()
        self.logger = logging.getLogger(__name__)
        self.db = DatabaseConnection()
        self.db.get_connection()

        flight_repo = DbFlightRepository(self.db)
        ticket_repo = DbTicketRepository(self.db)
        employee_repo = DbEmployeeRepository(self.db)

        self.flight_service = FlightService(flight_repo)
        self.ticket_service = TicketService(ticket_repo, flight_repo)
        self.employee_service = EmployeeService(employee_repo)

        self.clients = []
        self.clients_lock = threading.Lock()
        self.notification_clients = []
        self.notification_lock = threading.Lock()

    def start(self):
        server_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        server_socket.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        server_socket.bind((HOST, PORT))
        server_socket.listen(5)
        print(f"Server listening on {HOST}:{PORT}")

        notif_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        notif_socket.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        notif_socket.bind((HOST, NOTIFICATION_PORT))
        notif_socket.listen(5)
        print(f"Notification server listening on {HOST}:{NOTIFICATION_PORT}")

        notif_thread = threading.Thread(target=self.accept_notification_clients, args=(notif_socket,))
        notif_thread.daemon = True
        notif_thread.start()

        while True:
            client_socket, address = server_socket.accept()
            self.logger.info(f"New client connected: {address}")
            thread = threading.Thread(target=self.handle_client, args=(client_socket,))
            thread.daemon = True
            thread.start()

    def accept_notification_clients(self, notif_socket):
        while True:
            client_socket, address = notif_socket.accept()
            self.logger.info(f"Notification listener connected: {address}")
            print("Client registered as notification listener")
            with self.notification_lock:
                self.notification_clients.append(client_socket)
            # Start a thread to keep the connection alive
            thread = threading.Thread(target=self.keep_alive, args=(client_socket,))
            thread.daemon = True
            thread.start()

    def keep_alive(self, client_socket):
        while True:
            try:
                import time
                time.sleep(30)
                client_socket.sendall((4).to_bytes(4, byteorder='big'))
                client_socket.sendall(b'PING')
            except:
                with self.notification_lock:
                    if client_socket in self.notification_clients:
                        self.notification_clients.remove(client_socket)
                break

    def broadcast_notification(self, message):
        self.logger.info(f"Broadcasting notification: {message}")
        with self.notification_lock:
            disconnected = []
            for client in self.notification_clients:
                try:
                    msg = message.encode()
                    client.sendall(len(msg).to_bytes(4, byteorder='big'))
                    client.sendall(msg)
                except:
                    disconnected.append(client)
            for client in disconnected:
                self.notification_clients.remove(client)

    def handle_client(self, client_socket):
        while True:
            try:
                raw_len = self._recv_all(client_socket, 4)
                if not raw_len:
                    break
                msg_len = int.from_bytes(raw_len, byteorder='big')
                data = self._recv_all(client_socket, msg_len)
                if not data:
                    break

                if data == b'REGISTER_LISTENER':
                    self.logger.info("Client registered as notification listener")
                    print("Client registered as notification listener")
                    with self.notification_lock:
                        self.notification_clients.append(client_socket)
                    while True:
                        try:
                            import time
                            time.sleep(30)
                            client_socket.sendall((4).to_bytes(4, byteorder='big'))
                            client_socket.sendall(b'PING')
                        except:
                            break
                    with self.notification_lock:
                        if client_socket in self.notification_clients:
                            self.notification_clients.remove(client_socket)
                    break

                request = pb.Request()
                request.ParseFromString(data)
                self.logger.info(f"Received request type: {request.type}")
                response = self.process_request(request)
                response_data = response.SerializeToString()
                client_socket.sendall(len(response_data).to_bytes(4, byteorder='big'))
                client_socket.sendall(response_data)

            except Exception as e:
                self.logger.error(f"Error handling client: {e}")
                break

        client_socket.close()

    def _recv_all(self, sock, length):
        data = b''
        while len(data) < length:
            packet = sock.recv(length - len(data))
            if not packet:
                return None
            data += packet
        return data

    def process_request(self, request):
        response = pb.Response()
        try:
            with self.db.lock:
                if request.type == "GET_FLIGHTS":
                    flights = self.flight_service.get_all_flights()
                    response.type = "FLIGHT_LIST"
                    response.success = True
                    for f in flights:
                        flight = response.flights.add()
                        flight.id = f.id
                        flight.destination = f.destination
                        flight.departure_date_time = f"{f.departure_date}T{f.departure_time}"
                        flight.airport = f.airport
                        flight.total_seats = f.total_seats
                        flight.available_seats = f.available_seats

                elif request.type == "SEARCH_FLIGHTS":
                    flights = self.flight_service.search_by_destination(request.search_query)
                    response.type = "FLIGHT_LIST"
                    response.success = True
                    for f in flights:
                        flight = response.flights.add()
                        flight.id = f.id
                        flight.destination = f.destination
                        flight.departure_date_time = f"{f.departure_date}T{f.departure_time}"
                        flight.airport = f.airport
                        flight.total_seats = f.total_seats
                        flight.available_seats = f.available_seats

                elif request.type == "LOGIN":
                    employee = self.employee_service.login(request.username, request.password)
                    response.type = "LOGIN_RESPONSE"
                    if employee:
                        response.success = True
                        response.employee.id = employee.id
                        response.employee.username = employee.username
                        response.employee.name = employee.name
                    else:
                        response.success = False
                        response.error = "Invalid username or password"

                elif request.type == "BUY_TICKET":
                    from src.model.ticket import Ticket
                    from src.model.tourist import Tourist
                    t = request.ticket
                    ticket = Ticket(
                        flight_id=t.flight_id,
                        customer_name=t.customer_name,
                        customer_address=t.customer_address,
                        number_of_seats=t.number_of_seats
                    )
                    ticket.tourists = [Tourist(name=tourist.name) for tourist in t.tourists]
                    result = self.ticket_service.buy_ticket(ticket)
                    response.type = "BUY_TICKET_RESPONSE"
                    if result:
                        response.success = True
                        response.ticket.id = result.id
                        response.ticket.flight_id = result.flight_id
                        response.ticket.customer_name = result.customer_name
                        self.broadcast_notification("REFRESH")
                    else:
                        response.success = False
                        response.error = "Not enough seats available"

                elif request.type == "GET_TICKETS":
                    tickets = self.ticket_service.get_tickets_for_flight(request.flight_id)
                    response.type = "TICKETS_RESPONSE"
                    response.success = True
                    for t in tickets:
                        ticket = response.tickets.add()
                        ticket.id = t.id
                        ticket.flight_id = t.flight_id
                        ticket.customer_name = t.customer_name
                        ticket.customer_address = t.customer_address
                        ticket.number_of_seats = t.number_of_seats

                else:
                    response.success = False
                    response.error = f"Unknown request type: {request.type}"

        except Exception as e:
            self.logger.error(f"Error processing request: {e}", exc_info=True)
            response.success = False
            response.error = str(e)

        return response

if __name__ == "__main__":
    server = Server()
    server.start()