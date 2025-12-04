#pragma once
#include <string>
#include <stdexcept>
#include <utility> 

class Author {
    std::string name;
    int birthYear;

public:
    Author() : name("Unknown"), birthYear(1900) {}

    Author(std::string n, int year) : name(std::move(n)), birthYear(year) {
        if (year < 1850 || year > 2025) 
            throw std::invalid_argument("Invalid birth year");
    }

    const std::string& getName() const { return name; }
    int getBirthYear() const { return birthYear; }

    void setBirthYear(int year) {
        if (year < 1850 || year > 2025) 
            throw std::invalid_argument("Invalid birth year");
        birthYear = year;
    }

    std::string to_string() const {
        return name + " (" + std::to_string(birthYear) + ")";
    }
};