#!/bin/bash

cd "/home/ruslan/Документы/test_work_CPP/stayOut/"

echo "=== Управление проектом PhoneBook ==="

if [ ! -d "build" ]; then
    echo "Создание папки build..."
    mkdir build
    cd build
    echo "Конфигурация CMake..."
    cmake ..
else
    cd build
fi

case "$1" in
    "build")
        echo "Сборка основной версии..."
        make main
        ;;
    "debug")
        echo "Сборка отладочной версии..."
        make main_debug
        ;;
    "run")
        echo "Запуск программы..."
        if [ -f "main" ]; then
            ./main
        else
            echo "Сначала выполните сборку: ./build.sh build"
        fi
        ;;
    "debug-run")
        echo "Запуск отладочной версии..."
        if [ -f "main_debug" ]; then
            ./main_debug
        else
            echo "Сначала выполните отладочную сборку: ./build.sh debug"
        fi
        ;;
    "clean")
        echo "Очистка проекта..."
        make clean
        rm -f main main_debug
        ;;
    *)
        echo "Использование: $0 {build|debug|run|debug-run|clean}"
        echo "  build      - сборка основной версии"
        echo "  debug      - сборка отладочной версии"
        echo "  run        - запуск программы"
        echo "  debug-run  - запуск отладочной версии"
        echo "  clean      - очистка проекта"
        ;;
esac