#pragma once
#include <string>

class TouristModel {
public:
    int id;
    int ticketId;
    std::string name;

    TouristModel(int id, int ticketId, std::string name)
        : id(id), ticketId(ticketId), name(name) {
    }
};