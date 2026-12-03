#pragma once
#include <iostream>
#include <string>

#include"Input.h"

namespace kyrsach {
    inline User* login(Repository<User>& users) {
        std::cout << "\n=== ВХОД В СИСТЕМУ ===\n";
        const int MAX_ATTEMPTS = 3;

        for (int attempt = 1; attempt <= MAX_ATTEMPTS; ++attempt) {
            std::string user = readLine("Логин: ");
            std::string pass = readLine("Пароль: ");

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