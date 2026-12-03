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
inline void printMenuManager(Employee* me) {
    std::cout << "\n=== МЕНЮ МЕНЕДЖЕРА (" << me->getFullName() << ") ===\n"
        << "  1. Мой профиль\n"
        << "  2. Показать подчинённых (таблица)\n"
        << "  3. Управление навыками подчинённого\n"
        << "  4. Добавить подчинённого\n"
        << "  5. Удалить подчинённого\n"
        << "  0. Выход\n"
        << "==================================\n";
}
inline void menuManager(User* currentUser, Repository<Employee>& employees) {
    // Находим сотрудника, привязанного к этому аккаунту
    Employee* me = nullptr;
    try {
        me = employees.findById(currentUser->getPersonId());
    }
    catch (...) {}

    Manager* mgr = dynamic_cast<Manager*>(me);
    if (!mgr) {
        std::cout << "Ошибка: аккаунт не привязан к сотруднику-менеджеру.\n";
        return;
    }

    bool running = true;
    while (running) {
        printMenuManager(me);
        int choice = readInt("Выбор: ", 0, 5);

        switch (choice) {
        case 1: {
            printEmployeeDetails(me);
            break;
        }
        case 2: {
            const auto& subs = mgr->getSubordinates();
            if (subs.empty()) {
                std::cout << "У вас нет подчинённых.\n";
                break;
            }
            Table t({ "ID", "ФИО", "Роль", "Навыков", "Статус" });
            for (Employee* s : subs) {
                std::string st = (s->getStatus() == STATUS_ACTIVE) ? "Работает" : "Не работает";
                t.addRow({ std::to_string(s->getId()), s->getFullName(), s->getRole(), std::to_string(s->getSkillsCount()), st });
            }
            t.print();
            break;
        }
        case 3: {
            if (mgr->getSubordinates().empty()) {
                std::cout << "Нет подчинённых.\n";
                break;
            }
            int subId = readInt("Введите ID подчинённого: ");
            Employee* sub = nullptr;
            for (Employee* s : mgr->getSubordinates()) {
                if (s->getId() == subId) {
                    sub = s;
                    break;
                }
            }
            if (!sub) {
                std::cout << "Этот сотрудник не является вашим подчинённым.\n";
                break;
            }

            // Вложенное меню для навыков
            bool skillMenu = true;
            while (skillMenu) {
                std::cout << "\n--- НАВЫКИ СОТРУДНИКА " << sub->getFullName() << " ---\n"
                    << "  1. Добавить\n"
                    << "  2. Редактировать\n"
                    << "  3. Удалить\n"
                    << "  4. Показать\n"
                    << "  5. Сортировать\n"
                    << "  0. Назад\n"
                    << "-------------------------\n";
                int sc = readInt("Выбор: ", 0, 5);

                switch (sc) {
                case 1: addSkill(sub); break;
                case 2: editSkill(sub); break;
                case 3: deleteSkill(sub); break;
                case 4: showSkills(sub); break;
                case 5: sortSkills(sub); break;
                case 0: skillMenu = false; break;
                }
            }
            break;
        }
        case 4: {
            int id = readInt("Введите ID сотрудника, которого хотите сделать подчинённым: ");
            try {
                Employee* newSub = employees.findById(id);
                if (newSub == me) {
                    std::cout << "Нельзя быть подчинённым у себя.\n";
                    break;
                }
                mgr->addSubordinate(newSub);
                std::cout << "Сотрудник добавлен в подчинённые.\n";
            }
            catch (const NotFoundException& ex) {
                std::cout << "Ошибка: " << ex.what() << "\n";
            }
            break;
        }
        case 5: {
            int id = readInt("Введите ID подчинённого для удаления: ");
            mgr->removeSubordinate(id); // Метод из класса Manager
            std::cout << "Подчинённый удалён (если он был в списке).\n";
            break;
        }
        case 0: {
            running = false;
            break;
        }
        }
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