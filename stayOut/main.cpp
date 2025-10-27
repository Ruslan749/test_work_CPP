#include <iostream>
#include <limits>
#include "phonebook.h"

class Application {
private:
    PhoneBook phoneBook;

public:
    void run() {
        try {
            // Загрузка данных
            std::string filename;
            std::cout << "Введите имя файла с данными: ";
            std::cin >> filename;
            
            phoneBook.loadFromFile(filename);
            std::cout << "Загружено контактов: " << phoneBook.getContactCount() << std::endl;

            // Основной цикл программы
            while (true) {
                displayMenu();
                int choice = getUserChoice();
                
                if (choice == 0) {
                    std::cout << "Выход из программы." << std::endl;
                    break;
                }
                
                if (choice >= 1 && choice <= 3) {
                    std::cout << "Результат сортировки:" << std::endl;
                    phoneBook.sortAndPrint(choice);
                } else {
                    std::cout << "Неверный выбор! Попробуйте снова." << std::endl;
                }
                std::cout << std::endl;
            }

        } catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << std::endl;
        }
    }

private:
    void displayMenu() {
        std::cout << "Выберите тип сортировки:" << std::endl;
        std::cout << "Для сортировки по именам введите – 1" << std::endl;
        std::cout << "Для сортировки по фамилиям введите – 2" << std::endl;
        std::cout << "Для сортировки по телефонам введите – 3" << std::endl;
        std::cout << "Для выхода введите – 0" << std::endl;
        std::cout << "Ваш выбор: ";
    }

    int getUserChoice() {
        int choice;
        std::cin >> choice;
        
       
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        return choice;
    }
};

int main() {
    Application app;
    app.run();
    return 0;
}