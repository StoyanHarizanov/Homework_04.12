#pragma once
#include <string>
#include <stdexcept>
#include <utility>

class Member {
    std::string name;
    std::string memberId;
    int yearJoined;

public:
    Member() : name("Guest"), memberId("000"), yearJoined(2023) {}

    Member(std::string n, std::string id, int year)
        : name(std::move(n)), memberId(std::move(id)), yearJoined(year) {
        if (memberId.empty()) throw std::invalid_argument("Empty ID");
    }

    const std::string& getId() const { return memberId; }

    std::string to_string() const {
        return name + " (" + memberId + ")";
    }
};