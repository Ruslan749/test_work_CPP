#include "phonebook.h"
#include <fstream>
#include <algorithm>
#include <stdexcept>

void PhoneBook::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Не удалось открыть файл: " + filename);
    }

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) {
            parseAndAddContact(line);
        }
    }
    file.close();
}

void PhoneBook::parseAndAddContact(const std::string& line) {
    size_t colonPos = line.find(':');
    if (colonPos == std::string::npos) {
        throw std::invalid_argument("Некорректный формат строки: " + line);
    }

    std::string namePart = line.substr(0, colonPos);
    std::string phonePart = line.substr(colonPos + 1);
    
    // Удаление пробелов в начале и конце
    namePart.erase(0, namePart.find_first_not_of(" \t"));
    namePart.erase(namePart.find_last_not_of(" \t") + 1);
    phonePart.erase(0, phonePart.find_first_not_of(" \t"));
    phonePart.erase(phonePart.find_last_not_of(" \t") + 1);

    // Разделение имени и фамилии
    size_t spacePos = namePart.find(' ');
    if (spacePos == std::string::npos) {
        throw std::invalid_argument("Некорректный формат имени: " + namePart);
    }

    std::string lastName = namePart.substr(0, spacePos);
    std::string firstName = namePart.substr(spacePos + 1);

    contacts.emplace_back(firstName, lastName, phonePart);
}

void PhoneBook::sortAndPrint(int sortType) {
    switch (sortType) {
        case 1: // По именам
            std::sort(contacts.begin(), contacts.end(), 
                [](const Contact& a, const Contact& b) {
                    if (a.getFirstName() != b.getFirstName())
                        return a.getFirstName() < b.getFirstName();
                    if (a.getLastName() != b.getLastName())
                        return a.getLastName() < b.getLastName();
                    return a.getPhoneNumber() < b.getPhoneNumber();
                });
            for (const auto& contact : contacts) {
                contact.printByName();
            }
            break;

        case 2: // По фамилиям
            std::sort(contacts.begin(), contacts.end(), 
                [](const Contact& a, const Contact& b) {
                    if (a.getLastName() != b.getLastName())
                        return a.getLastName() < b.getLastName();
                    if (a.getFirstName() != b.getFirstName())
                        return a.getFirstName() < b.getFirstName();
                    return a.getPhoneNumber() < b.getPhoneNumber();
                });
            for (const auto& contact : contacts) {
                contact.printByLastName();
            }
            break;

        case 3: // По телефонам
            std::sort(contacts.begin(), contacts.end(), 
                [](const Contact& a, const Contact& b) {
                    return a.getPhoneNumber() < b.getPhoneNumber();
                });
            for (const auto& contact : contacts) {
                contact.printByPhone();
            }
            break;

        default:
            std::cout << "Неверный выбор сортировки!" << std::endl;
    }
}