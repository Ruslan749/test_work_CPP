#ifndef CONTACT_H
#define CONTACT_H

#include <string>
#include <iostream>

class Contact {
private:
    std::string firstName;
    std::string lastName;
    std::string phoneNumber;

public:
    Contact(const std::string& first, const std::string& last, const std::string& phone);

    // Геттеры
    std::string getFirstName() const { return firstName; }
    std::string getLastName() const { return lastName; }
    std::string getPhoneNumber() const { return phoneNumber; }

    // Методы для вывода в разных форматах
    void printByName() const;
    void printByLastName() const;
    void printByPhone() const;
};

#endif