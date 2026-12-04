#include <iostream>
#include <windows.h>

#include"Classes.h"
#include"Utilities.h"
#include"Menus.h"

using namespace kyrsach;

// Прямые объявления подменю.
void employeesMenu(Repository<Employee>& employees,
    Repository<Position>& positions);

void candidatesMenu(Repository<Candidate>& candidates,
    Repository<Position>& positions);

void positionsMenu(Repository<Position>& positions);

void createEmployeeMenu(Repository<Employee>& employees);

void menuEmployeeOperations(Repository<Employee>& employees,
    Repository<Position>& positions);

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
    // Порядок объявления важен:
    // positions — первым → удалится последним.
    // employees/candidates — позже → удалятся раньше.
    // (Они держат невладеемые указатели на Position.)
    Repository<Position> positions;
    Repository<Employee> employees;
    Repository<Candidate> candidates;
    Repository<User> users;

    const std::string dataPrefix = "data_";

    // Пробуем загрузить всё из файлов
    try {
        Storage::loadAll(dataPrefix, positions, employees, candidates, users);
    }
    catch (...) {}

    // Если пользователей нет (первый запуск) — создаем дефолтного админа
    if (users.empty()) {
        users.add(new User(1, "admin", "admin", ROLE_ADMIN, -1));
        try {
            Storage::saveUsers(dataPrefix + "users.txt", users);
        }
        catch (...) {}
        std::cout << "[Система] Создан аккаунт по умолчанию: admin / admin\n";
    }

    // Авторизация
    User* currentUser = login(users);
    if (currentUser == nullptr) return 0;

    // РАСПРЕДЕЛЕНИЕ ПО РОЛЯМ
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

    return 0;
}