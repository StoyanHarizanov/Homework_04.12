📚 Проект: Мини Библиотечна Система (Library System)

Описание

Проектът „Мини Библиотечна Система“ представлява малка C++ система, която моделира управлението на книги, автори, читатели и заеми чрез пет взаимосвързани класа: Author, Book, Member, Loan и Library.

Той има за цел да демонстрира прилагането на ключови обектно-ориентирани концепции в C++, фокусирайки се върху:

Rule of 5: Коректно дефиниране на конструкторите, деструктора и операторите за присвояване.

Статични членове: Използване на брояч за следене на живите инстанции на клас Book.

Const-коректност и Валидация на данни.

Структура на Проекта

Структурата на директорията е следната:

dealership/
├── Author.h
├── Book.h
├── Member.h
├── Loan.h
├── Library.h
├── README.md
├── main.cpp
└── library (изпълним файл)


Какво да предадете

За успешно предаване на проекта е необходимо да предоставите:

Линк към GitHub хранилище, което да включва:

Изходен код (.h/.cpp файлове).

Файл README.md (настоящият файл).

Файл README.md, който да съдържа:

Инструкции за компилация.

Кратко описание на класовете.

Примерен изход от програмата.

Компилация и Изпълнение

Кодът е написан с използване на C++17 (за inline static инициализация).

Отворете терминал в директорията с изходния код и изпълнете командата за компилиране:

g++ -std=gnu++17 -Wall -Wextra -O2 -o library main.cpp 



След това стартирайте програмата:

./library


Ключови Класове

Клас Author

Представя автор на книга.

Членове: std::string name, int birthYear

Методи: Author(std::string n, int y) (валидира годината), setBirthYear(int y) (с валидация), to_string() (const).

Клас Book (Специални изисквания)

Представя книга и управлява жизнения си цикъл чрез Rule of 5.

Членове: std::string title, Author author, int year, double price, std::string isbn.

Статичен брояч: static int totalBooks – следи всички създадени и унищожени инстанции.

Методи:

Rule of 5: Всички пет специални метода (копиращ/преместващ конструктор и оператор, деструктор) са дефинирани, за да управляват коректно totalBooks.

setPrice(double p) (валидира за неотрицателност).

static getTotalBooks() (const).

Клас Member

Представя регистриран читател.

Членове: std::string name, std::string memberId, int yearJoined.

Методи: Конструкторът валидира за непразен memberId.

Клас Loan (Валидация)

Представя заем на книга.

Членове: std::string isbn, std::string memberId, std::string startDate, std::string dueDate, bool returned.

Методи:

Конструкторът валидира, че dueDate не е преди startDate.

markReturned(), isOverdue() (const).

Клас Library (Управление)

Представя самата автокъща, която управлява колекциите.

Членове: std::vector<Book> books, std::vector<Member> members, std::vector<Loan> loans.

Методи:

addBook(const Book& c), addMember().

isBookAvailable() – проверява за активен заем.

loanBook(), returnBook().

findByAuthor(const std::string& name) – връща всички книги от даден автор.

to_string() – връща общата статистика.

Примерен Изход

Изходът от изпълнението на main.cpp демонстрира успешно управление на заемите и коректното отчитане на живите обекти:

Library Stats:
Total Books in Stock: 2
Members: 1
Total Loans Created: 0
Loan created.
Available ISBN-001? false
Available ISBN-001? true
Books by Vazov:
 - Pod igoto - Ivan Vazov (1894) 25.500000 lv. [ISBN:ISBN-001]
 - Nema zemya - Ivan Vazov (1900) 18.900000 lv. [ISBN:ISBN-002]
Total books instances alive: 4


Забележка: Стойността Total books instances alive: 4 е коректна, тъй като отчита двата локални обекта и техните две копия, съхранени във вектора на Library.
