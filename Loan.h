#pragma once
#include <string>
#include <stdexcept>
#include <utility>

class Loan {
    std::string isbn;
    std::string memberId;
    std::string startDate;
    std::string dueDate;
    bool returned;

public:
    Loan(std::string bookIsbn, std::string memId, std::string start, std::string due)
        : isbn(std::move(bookIsbn)), memberId(std::move(memId)), 
          startDate(std::move(start)), dueDate(std::move(due)), returned(false) {
        
        if (dueDate < startDate) throw std::invalid_argument("Invalid dates");
    }

    void markReturned() { returned = true; }
    bool isReturned() const { return returned; }
    
    bool isOverdue(const std::string& today) const {
        return !returned && (today > dueDate);
    }

    const std::string& getIsbn() const { return isbn; }
    const std::string& getMemberId() const { return memberId; }
};