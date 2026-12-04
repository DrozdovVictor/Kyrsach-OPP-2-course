#pragma once
#include <iostream>
#include <string>

#include <conio.h> // для _getch() (работает только на Windows)

#include"Input.h"

namespace kyrsach {
    inline std::string readPassword(const std::string& prompt) {
        std::cout << prompt;
        std::string password;
        char ch;

        // Читаем по одному символу, пока не нажмут Enter (в Windows это '\r')
        while ((ch = _getch()) != '\r') {
            if (ch == '\b') { // Обработка Backspace
                if (!password.empty()) {
                    password.pop_back();
                    std::cout << "\b \b"; // Стираем звездочку с экрана
                }
            }
            else {
                password += ch;
                std::cout << '*'; // Выводим звездочку вместо символа
            }
        }
        std::cout << "\n";
        return password;
    }

    inline User* login(Repository<User>& users) {
        std::cout << "\n=== ВХОД В СИСТЕМУ ===\n";
        const int MAX_ATTEMPTS = 3;

        for (int attempt = 1; attempt <= MAX_ATTEMPTS; ++attempt) {
            std::string user = readLine("Логин: ");
            std::string pass = readPassword("Пароль: ");

            for (User* u : users.getAll()) {
                if (u->getLogin() == user && u->getPassword() == pass) {
                    //std::cout << "\nУспешный вход! Добро пожаловать, " << u->getLogin() << " (" << u->getRoleName() << ").\n";
                    std::cout << "\nДобро пожаловать, " << u->getLogin() << "!\n";
                    return u;
                }
            }
            std::cout << "Неверный логин или пароль. Осталось попыток: " << (MAX_ATTEMPTS - attempt) << "\n";
        }
        std::cout << "Превышено число попыток. Выход.\n";
        return nullptr;
    }
}