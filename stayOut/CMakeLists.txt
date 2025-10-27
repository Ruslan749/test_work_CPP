cmake_minimum_required(VERSION 3.10)
project(PhoneBookApp)

# Установка стандарта C++
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Включение всех предупреждений
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -pedantic")

# Список исходных файлов
set(SOURCES
    main.cpp
    contact.cpp
    phonebook.cpp
)

# Основной исполняемый файл
add_executable(main ${SOURCES})

# Release конфигурация (по умолчанию)
set_target_properties(main PROPERTIES
    COMPILE_FLAGS_RELEASE "-O2 -DNDEBUG"
    OUTPUT_NAME "main"
)

# Debug конфигурация
add_executable(main_debug ${SOURCES})
set_target_properties(main_debug PROPERTIES
    COMPILE_FLAGS "-g -O0 -DDEBUG"
    OUTPUT_NAME "main_debug"
)

# Простые пользовательские задачи
add_custom_target(build
    COMMAND make main
    COMMENT "Сборка основной версии программы"
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)

add_custom_target(debug
    COMMAND make main_debug
    COMMENT "Сборка отладочной версии с символами"
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)

add_custom_target(run
    COMMAND ./main
    DEPENDS main
    COMMENT "Запуск основной версии программы"
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)

add_custom_target(debug_run
    COMMAND ./main_debug
    DEPENDS main_debug
    COMMENT "Запуск отладочной версии программы"
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)

add_custom_target(clean_all
    COMMAND make clean
    COMMAND ${CMAKE_COMMAND} -E remove -f main main_debug
    COMMENT "Очистка проекта"
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)

configure_file(contacts.txt ${CMAKE_BINARY_DIR}/contacts.txt COPYONLY)

# Информационное сообщение
message(STATUS " ")
message(STATUS "Доступные задачи после 'make':")
message(STATUS "  make build     - Сборка основной версии")
message(STATUS "  make debug     - Сборка отладочной версии")
message(STATUS "  make run       - Запуск программы")
message(STATUS "  make debug_run - Запуск отладочной версии")
message(STATUS "  make clean_all - Очистка проекта")
message(STATUS " ")