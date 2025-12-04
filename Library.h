#pragma once
#include <string>
#include <vector>
#include "Book.h"
#include "Member.h"
#include "Loan.h"

class Library {
    std::vector<Book> books;
    std::vector<Member> members;
    std::vector<Loan> loans;

public:
    void addBook(const Book& b) { books.push_back(b); }
    void addMember(const Member& m) { members.push_back(m); }

    bool hasBook(const std::string& isbn) const {
        for (const auto& b : books)
            if (b.getIsbn() == isbn) return true;
        return false;
    }

    bool isBookAvailable(const std::string& isbn) const {
        if (!hasBook(isbn)) return false;
        for (const auto& l : loans)
            if (l.getIsbn() == isbn && !l.isReturned()) return false;
        return true;
    }

    bool loanBook(const std::string& isbn, const std::string& mId, const std::string& start, const std::string& due) {
        if (!isBookAvailable(isbn)) return false;
        
        bool mExists = false;
        for(const auto& m : members) if(m.getId() == mId) mExists = true;
        if (!mExists) return false;

        loans.emplace_back(isbn, mId, start, due);
        return true;
    }

    bool returnBook(const std::string& isbn, const std::string& mId) {
        for (auto& l : loans) {
            if (l.getIsbn() == isbn && l.getMemberId() == mId && !l.isReturned()) {
                l.markReturned();
                return true;
            }
        }
        return false;
    }

    std::vector<Book> findByAuthor(const std::string& authorName) const {
        std::vector<Book> result;
        for (const auto& b : books) {
            if (b.getAuthor().getName().find(authorName) != std::string::npos)
                result.push_back(b);
        }
        return result;
    }

    std::string to_string() const {
        return "Library Stats:\n" 
               "Total Books in Stock: " + std::to_string(books.size()) + "\n" +
               "Members: " + std::to_string(members.size()) + "\n" +
               "Total Loans Created: " + std::to_string(loans.size());
    }
};