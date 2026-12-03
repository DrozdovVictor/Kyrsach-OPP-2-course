#pragma once

// МЕНЮ АДМИНИСТРАТОРА
inline void printMenuAdmin(User* currentUser) {
    std::cout << "\n=== ГЛАВНОЕ МЕНЮ (АДМИНИСТРАТОР: " << currentUser->getLogin() << ") ===\n"
        << "  1. Сотрудники\n"
        << "  2. Кандидаты\n"
        << "  3. Должности\n"
        << "  4. Отчёты\n"
        << "  5. Управление пользователями (в разработке)\n"
        << "  6. Сохранить в файл\n"
        << "  7. Загрузить из файла\n"
        << "  0. Выход\n"
        << "===============================================\n";
}
inline void menuAdmin(User* currentUser, Repository<Position>& positions,
    Repository<Employee>& employees, Repository<Candidate>& candidates,
    Repository<User>& users) {
    const std::string dataPrefix = "data_";
    bool running = true;
    while (running) {
        printMenuAdmin(currentUser);
        int choice = readInt("Выбор: ", 0, 7);

        switch (choice) {
        case 1: employeesMenu(employees, positions, candidates); break;
        case 2: candidatesMenu(candidates, positions); break;
        case 3: positionsMenu(positions, employees, candidates); break;
        case 4: reportsMenu(employees, candidates); break;
        case 5: std::cout << "\n[Панель управления пользователями появится в Шаге 5]\n"; break;
        case 6: {
            try {
                Storage::saveAll(dataPrefix, positions, employees, candidates, users);
                std::cout << "Данные сохранены ("
                    << dataPrefix << "positions.txt, "
                    << dataPrefix << "employees.txt, "
                    << dataPrefix << "candidates.txt, "
                    << dataPrefix << "users.txt).\n";
            }
            catch (const std::exception& ex) {
                std::cout << "Ошибка сохранения: " << ex.what() << "\n";
            }
            break;
        }
        case 7: {
            try {
                Storage::loadAll(dataPrefix, positions, employees, candidates, users);
                std::cout << "Данные загружены.\n"
                    << "  Должностей:  " << positions.size() << "\n"
                    << "  Сотрудников: " << employees.size() << "\n"
                    << "  Кандидатов:  " << candidates.size() << "\n";
            }
            catch (const std::exception& ex) {
                std::cout << "Ошибка загрузки: " << ex.what() << "\n";
            }
            break;
        }
        case 0: {
            running = false;
            std::cout << "Выход. До свидания.\n";
            break;
        }
        }
    }
}

// МЕНЮ HR-СПЕЦИАЛИСТА
inline void menuHR(User* currentUser, Repository<Position>& positions,
    Repository<Employee>& employees, Repository<Candidate>& candidates,
    Repository<User>& users) {
    bool running = true;
    while (running) {
        std::cout << "\n=== ГЛАВНОЕ МЕНЮ (HR: " << currentUser->getLogin() << ") ===\n"
            << "  1. Сотрудники\n"
            << "  2. Кандидаты\n"
            << "  3. Должности\n"
            << "  4. Кандидаты по статусам (отчёт)\n"
            << "  5. Сохранить в файл\n"
            << "  6. Загрузить из файла\n"
            << "  0. Выход\n"
            << "========================================\n";
        int choice = readInt("Выбор: ", 0, 6);

        switch (choice) {
        case 1: employeesMenu(employees, positions, candidates); break;
        case 2: candidatesMenu(candidates, positions); break;
        case 3: positionsMenu(positions, employees, candidates); break;
        case 4: reportCandidatesByStatus(candidates); break; // Только этот отчёт
        case 5: {
            try {
                Storage::saveAll("data_", positions, employees, candidates, users);
                std::cout << "Данные сохранены.\n";
            }
            catch (const std::exception& ex) { std::cout << "Ошибка: " << ex.what() << "\n"; }
            break;
        }
        case 6: {
            try {
                Storage::loadAll("data_", positions, employees, candidates, users);
                std::cout << "Данные загружены.\n";
            }
            catch (const std::exception& ex) { std::cout << "Ошибка: " << ex.what() << "\n"; }
            break;
        }
        case 0: running = false; break;
        }
    }
}

// МЕНЮ МЕНЕДЖЕРА
inline void menuManager(User* currentUser, Repository<Employee>& employees) {
    std::cout << "\n=== ГЛАВНОЕ МЕНЮ (МЕНЕДЖЕР: " << currentUser->getLogin() << ") ===\n"
        << "  1. Мои подчинённые (в разработке)\n"
        << "  2. Мой профиль (в разработке)\n"
        << "  0. Выход\n"
        << "========================================\n";
    int choice = readInt("Выбор: ", 0, 2);
    if (choice == 1 || choice == 2) {
        std::cout << "\n[Функционал появится в Шаге 3]\n";
    }
}

// МЕНЮ СОТРУДНИКА
inline void menuEmployee(User* currentUser, Repository<Employee>& employees) {
    std::cout << "\n=== ГЛАВНОЕ МЕНЮ (СОТРУДНИК: " << currentUser->getLogin() << ") ===\n"
        << "  1. Мой профиль (в разработке)\n"
        << "  0. Выход\n"
        << "===============================\n";
    int choice = readInt("Выбор: ", 0, 1);
    if (choice == 1) {
        std::cout << "\n[Функционал появится в Шаге 4]\n";
    }
}