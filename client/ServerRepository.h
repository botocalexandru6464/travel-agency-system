#pragma once
#include <string>
#include <vector>
#include <winsock2.h>
#include <ws2tcpip.h>
#include "Flight.h"
#include "Employee.h"
#include "Ticket.h"
#include "TouristModel.h"
#include "travel_agency.pb.h"

#pragma comment(lib, "ws2_32.lib")

class ServerRepository {
private:
    std::string host;
    int port;
    SOCKET sock;

    bool connectToServer() {
        sock = socket(AF_INET, SOCK_STREAM, 0);
        sockaddr_in serverAddr{};
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(port);
        inet_pton(AF_INET, host.c_str(), &serverAddr.sin_addr);
        return connect(sock, (sockaddr*)&serverAddr, sizeof(serverAddr)) == 0;
    }

    void sendMessage(const std::string& data) {
        uint32_t len = htonl((uint32_t)data.size());
        send(sock, (char*)&len, 4, 0);
        send(sock, data.c_str(), (int)data.size(), 0);
    }

    std::string receiveMessage() {
        uint32_t len = 0;
        recv(sock, (char*)&len, 4, MSG_WAITALL);
        len = ntohl(len);
        std::string buffer(len, '\0');
        recv(sock, buffer.data(), len, MSG_WAITALL);
        return buffer;
    }

    travel_agency::Response sendRequest(travel_agency::Request& request) {
        connectToServer();
        sendMessage(request.SerializeAsString());
        std::string responseData = receiveMessage();
        travel_agency::Response response;
        response.ParseFromString(responseData);
        closesocket(sock);
        return response;
    }

public:
    ServerRepository(std::string host = "127.0.0.1", int port = 55555)
        : host(host), port(port), sock(INVALID_SOCKET) {
    }

    std::vector<Flight> getAllFlights() {
        travel_agency::Request request;
        request.set_type("GET_FLIGHTS");
        auto response = sendRequest(request);
        std::vector<Flight> flights;
        for (const auto& f : response.flights())
            flights.push_back(Flight(f.id(), f.destination(), f.departure_date_time(),
                f.airport(), f.total_seats(), f.available_seats()));
        return flights;
    }

    std::vector<Flight> searchFlights(const std::string& destination) {
        travel_agency::Request request;
        request.set_type("SEARCH_FLIGHTS");
        request.set_search_query(destination);
        auto response = sendRequest(request);
        std::vector<Flight> flights;
        for (const auto& f : response.flights())
            flights.push_back(Flight(f.id(), f.destination(), f.departure_date_time(),
                f.airport(), f.total_seats(), f.available_seats()));
        return flights;
    }

    Employee* login(const std::string& username, const std::string& password) {
        travel_agency::Request request;
        request.set_type("LOGIN");
        request.set_username(username);
        request.set_password(password);
        auto response = sendRequest(request);
        if (response.success())
            return new Employee(response.employee().id(), response.employee().username(),
                "", response.employee().name());
        return nullptr;
    }

    Ticket* buyTicket(const Ticket& ticket, const std::vector<TouristModel>& tourists) {
        travel_agency::Request request;
        request.set_type("BUY_TICKET");
        auto* t = request.mutable_ticket();
        t->set_flight_id(ticket.flightId);
        t->set_customer_name(ticket.customerName);
        t->set_customer_address(ticket.customerAddress);
        t->set_number_of_seats(ticket.numberOfSeats);
        for (const TouristModel& tourist : tourists) {
            auto* tr = t->add_tourists();
            tr->set_name(tourist.name);
        }
        auto response = sendRequest(request);
        if (response.success())
            return new Ticket(response.ticket().id(), response.ticket().flight_id(),
                response.ticket().customer_name(), response.ticket().customer_address(),
                response.ticket().number_of_seats(), "");
        return nullptr;
    }

    std::vector<Ticket> getTicketsForFlight(int flightId) {
        travel_agency::Request request;
        request.set_type("GET_TICKETS");
        request.set_flight_id(flightId);
        auto response = sendRequest(request);
        std::vector<Ticket> tickets;
        for (const auto& t : response.tickets())
            tickets.push_back(Ticket(t.id(), t.flight_id(), t.customer_name(),
                t.customer_address(), t.number_of_seats(), ""));
        return tickets;
    }
};