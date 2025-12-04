#pragma once
#include <string>
#include <utility>
#include <stdexcept>
#include "Author.h"

class Book {
    std::string title;
    Author author;
    int year;
    double price;
    std::string isbn;
    
    static int totalBooks;

public:
    Book() : title("Untitled"), year(2000), price(0.0), isbn("000") { 
        ++totalBooks; 
    }

    Book(std::string t, Author a, int y, double p, std::string i)
        : title(std::move(t)), author(std::move(a)), year(y), price(p), isbn(std::move(i)) {
        
        if (p < 0) throw std::invalid_argument("Negative price");
        if (y < 0) throw std::invalid_argument("Invalid year");
        
        ++totalBooks;
    }
    
    Book(const Book& other)
        : title(other.title), author(other.author), year(other.year), 
          price(other.price), isbn(other.isbn) {
        ++totalBooks;
    }

    Book(Book&& other) noexcept
        : title(std::move(other.title)), author(std::move(other.author)), 
          year(other.year), price(other.price), isbn(std::move(other.isbn)) {
        ++totalBooks;
    }

    ~Book() {
        --totalBooks;
    }

    Book& operator=(const Book& other) {
        if (this != &other) {
            title = other.title; author = other.author;
            year = other.year; price = other.price; isbn = other.isbn;
        }
        return *this;
    }

    Book& operator=(Book&& other) noexcept {
        if (this != &other) {
            title = std::move(other.title); author = std::move(other.author);
            year = other.year; price = other.price; isbn = std::move(other.isbn);
        }
        return *this;
    }

    const std::string& getIsbn() const { return isbn; }
    const std::string& getTitle() const { return title; }
    const Author& getAuthor() const { return author; }
    
    std::string to_string() const {
        return title + " - " + author.getName() + " (" + std::to_string(year) + ") " 
               + std::to_string(price) + " lv. [ISBN:" + isbn + "]";
    }

    static int getTotalBooks() { return totalBooks; }
};

inline int Book::totalBooks = 0;