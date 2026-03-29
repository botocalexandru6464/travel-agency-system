#pragma once
#include <string>

class Tourist {
public:
    int id;
    int ticketId;
    std::string name;

    Tourist(int id, int ticketId, std::string name)
        : id(id), ticketId(ticketId), name(name) {}
};