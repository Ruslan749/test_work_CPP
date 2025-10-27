#ifndef PHONEBOOK_H
#define PHONEBOOK_H

#include "contact.h"
#include <vector>
#include <string>

class PhoneBook {
private:
    std::vector<Contact> contacts;

public:
    // Загрузка данных из файла
    void loadFromFile(const std::string& filename);
    
    // Парсинг строки и добавление контакта
    void parseAndAddContact(const std::string& line);
    
    // Сортировка и вывод
    void sortAndPrint(int sortType);
    
    // Получение количества контактов
    size_t getContactCount() const { return contacts.size(); }
};

#endif