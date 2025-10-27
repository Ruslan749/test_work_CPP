#include "contact.h"

Contact::Contact(const std::string& first, const std::string& last, const std::string& phone)
    : firstName(first), lastName(last), phoneNumber(phone) {}

void Contact::printByName() const {
    std::cout << firstName << " " << lastName << ": " << phoneNumber << std::endl;
}

void Contact::printByLastName() const {
    std::cout << lastName << " " << firstName << ": " << phoneNumber << std::endl;
}

void Contact::printByPhone() const {
    std::cout << phoneNumber << ": " << lastName << " " << firstName << std::endl;
}