#include <iostream>
#include <windows.h>

#include"Classes.h"
#include"Utilities.h"
#include"Menus.h"

using namespace kyrsach;

// TO DO
// Логин в 1 регистре
// Свой класс ошибок - есть
// Фильтр, поиск - есть
// Админ должен уметь делать других админов и менять роли другим пользователям
// Должен быть отчёт, который выводит всё.
// Реализовать взаимодействие админа и пользователя, причём взаимодействие с 2 сторон.
// Сделать очищение консоли после каждого ввода

int main() {
    setlocale(LC_ALL, "rus");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // Создаем репозитории
    // Порядок объявления важен
    Repository<Position> positions;
    Repository<Employee> employees;
    Repository<Candidate> candidates;
    Repository<User> users;

    const std::string dataPrefix = "data_";

    // Загрузка всего из файлов
    try {
        Storage::loadAll(dataPrefix, positions, employees, candidates, users);
    }
    catch (...) {}

    // Если пользователей нет (первый запуск) — создаем дефолтного админа
    if (users.empty()) {
        users.add(new User(1, "admin", hashPassword("admin"), ROLE_ADMIN, -1));
        try {
            Storage::saveUsers(dataPrefix + "users.txt", users);
        }
        catch (...) {}
        std::cout << "[Система] Создан аккаунт по умолчанию: admin / admin\n";
    }

    // Авторизация
    User* currentUser = login(users);

    if (currentUser == nullptr) {
        // Если не смог войти, сохраняем на всякий случай и выходим
        try { Storage::saveAll(dataPrefix, positions, employees, candidates, users); }
        catch (...) {}
        return 0;
    }

    // Распределение по ролям
    if (currentUser->getRole() == ROLE_ADMIN) {
        menuAdmin(currentUser, positions, employees, candidates, users);
    }
    else if (currentUser->getRole() == ROLE_HR) {
        menuHR(currentUser, positions, employees, candidates, users);
    }
    else if (currentUser->getRole() == ROLE_MANAGER) {
        menuManager(currentUser, employees);
    }
    else {
        // ROLE_EMPLOYEE и все остальные
        menuEmployee(currentUser, positions, employees, candidates, users);
    }

    // Сохранение при выходе
    try {
        Storage::saveAll(dataPrefix, positions, employees, candidates, users);
        std::cout << "\n[Система] Данные автоматически сохранены.\n";
    }
    catch (const std::exception& ex) {
        std::cout << "\n[Ошибка] Не удалось сохранить данные: " << ex.what() << "\n";
    }

    return 0;
}