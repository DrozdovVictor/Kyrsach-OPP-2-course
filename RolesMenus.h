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
inline void printMenuHR(User* currentUser) {
    std::cout << "\n=== ГЛАВНОЕ МЕНЮ (HR: " << currentUser->getLogin() << ") ===\n"
        << "  1. Нанять кандидата\n"
        << "  2. Управление кандидатами (CRUD, поиск, фильтр)\n"
        << "  3. Управление должностями\n"
        << "  4. Отчёт: Кандидаты по статусам\n"
        << "  5. Сохранить в файл\n"
        << "  6. Загрузить из файла\n"
        << "  0. Выход\n"
        << "========================================\n";
}
inline void menuHR(User* currentUser, Repository<Position>& positions,
    Repository<Employee>& employees, Repository<Candidate>& candidates,
    Repository<User>& users) {
    bool running = true;
    while (running) {
        printMenuHR(currentUser);
        int choice = readInt("Выбор: ", 0, 6);

        switch (choice) {
        case 1: {
            hireCandidate(employees, candidates, positions);
            break;
        }
        case 2: {
            candidatesMenu(candidates, positions);
            break;
        }
        case 3: {
            positionsMenu(positions, employees, candidates);
            break;
        }
        case 4: {
            reportCandidatesByStatus(candidates);
            break;
        }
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
        case 0: {
            running = false;
            break;
        }
        }
    }
}

// МЕНЮ МЕНЕДЖЕРА
// Работа с подчинёнными
inline void searchSubordinates(Manager* mgr) {
    std::string query = readLine("Введите ФИО или его часть: ");
    if (query.empty()) return;
    std::string lowerQuery = toLower(query);

    Table t({ "ID", "ФИО", "Роль", "Статус" });
    int found = 0;
    for (Employee* e : mgr->getSubordinates()) {
        if (toLower(e->getFullName()).find(lowerQuery) != std::string::npos) {
            std::string st = (e->getStatus() == STATUS_ACTIVE) ? "Работает" : "Не работает";
            t.addRow({ std::to_string(e->getId()), e->getFullName(), e->getRole(), st });
            found++;
        }
    }
    if (found > 0) t.print();
    else std::cout << "Ваши подчинённые с таким ФИО не найдены.\n";
}
inline void filterSubordinates(Manager* mgr) {
    std::cout << "Выберите статус: 0-Работает, 1-Отпуск, 2-Уволен\n";
    int statusFilter = readInt("Статус: ", 0, 2);

    Table t({ "ID", "ФИО", "Роль", "Статус" });
    int found = 0;
    for (Employee* e : mgr->getSubordinates()) {
        if (e->getStatus() == statusFilter) {
            std::string st = (e->getStatus() == STATUS_ACTIVE) ? "Работает" : (e->getStatus() == STATUS_VACATION) ? "Отпуск" : "Уволен";
            t.addRow({ std::to_string(e->getId()), e->getFullName(), e->getRole(), st });
            found++;
        }
    }
    if (found > 0) t.print();
    else std::cout << "Подчинённых с таким статусом не найдено.\n";
}
inline void sortSubordinates(Manager* mgr) {
    std::cout << "\n--- СОРТИРОВКА ПОДЧИНЁННЫХ ---\n"
        << "  1. Статус по возрастанию\n"
        << "  2. Статус по убыванию\n"
        << "  0. Назад\n"
        << "-----------------------------\n";
    int choice = readInt("Выбор: ", 0, 2);
    if (choice == 0) return;

    auto list = mgr->getSubordinates();
    std::sort(list.begin(), list.end(), [choice](Employee* a, Employee* b) {
        if (choice == 1) return a->getStatus() < b->getStatus();
        else return a->getStatus() > b->getStatus();
        });

    Table t({ "ID", "ФИО", "Роль", "Статус" });
    for (Employee* e : list) {
        std::string st = (e->getStatus() == STATUS_ACTIVE) ? "Работает" : (e->getStatus() == STATUS_VACATION) ? "Отпуск" : "Уволен";
        t.addRow({ std::to_string(e->getId()), e->getFullName(), e->getRole(), st });
    }
    t.print();
}

inline void printMenuManager(Employee* me) {
    std::cout << "\n=== МЕНЮ МЕНЕДЖЕРА (" << me->getFullName() << ") ===\n"
        << "  1. Мой профиль\n"
        << "  2. Показать подчинённых\n"
        << "  3. Поиск подчинённых\n"
        << "  4. Фильтр подчинённых\n"
        << "  5. Сортировка подчинённых\n"
        << "  6. Управление навыками подчинённого\n"
        << "  7. Добавить подчинённого\n"
        << "  8. Удалить подчинённого\n"
        << "  0. Выход\n"
        << "====================================\n";
}
inline void menuManager(User* currentUser, Repository<Employee>& employees) {
    Employee* me = nullptr;
    try { me = employees.findById(currentUser->getPersonId()); }
    catch (...) {}

    Manager* mgr = dynamic_cast<Manager*>(me);
    if (!mgr) {
        std::cout << "Ошибка: аккаунт не привязан к сотруднику-менеджеру.\n";
        return;
    }

    bool running = true;
    while (running) {
        printMenuManager(me);
        int choice = readInt("Выбор: ", 0, 8);

        switch (choice) {
        case 1: printEmployeeDetails(me); break;
        case 2: {
            const auto& subs = mgr->getSubordinates();
            if (subs.empty()) { std::cout << "У вас нет подчинённых.\n"; break; }
            Table t({ "ID", "ФИО", "Роль", "Навыков", "Статус" });
            for (Employee* s : subs) {
                std::string st = (s->getStatus() == STATUS_ACTIVE) ? "Работает" : "Не работает";
                t.addRow({ std::to_string(s->getId()), s->getFullName(), s->getRole(), std::to_string(s->getSkillsCount()), st });
            }
            t.print();
            break;
        }
        case 3: searchSubordinates(mgr); break;
        case 4: filterSubordinates(mgr); break;
        case 5: sortSubordinates(mgr); break;
        case 6: {
            if (mgr->getSubordinates().empty()) { std::cout << "Нет подчинённых.\n"; break; }
            int subId = readInt("Введите ID подчинённого: ");
            Employee* sub = nullptr;
            for (Employee* s : mgr->getSubordinates()) {
                if (s->getId() == subId) { sub = s; break; }
            }
            if (!sub) { std::cout << "Этот сотрудник не является вашим подчинённым.\n"; break; }

            bool skillMenu = true;
            while (skillMenu) {
                std::cout << "\n--- НАВЫКИ СОТРУДНИКА " << sub->getFullName() << " ---\n"
                    << "  1. Добавить\n  2. Редактировать\n  3. Удалить\n"
                    << "  4. Показать\n  5. Сортировать\n  0. Назад\n"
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
        case 7: {
            int id = readInt("Введите ID сотрудника, которого хотите сделать подчинённым: ");
            try {
                Employee* newSub = employees.findById(id);
                if (newSub == me) { std::cout << "Нельзя быть подчинённым у себя.\n"; break; }
                mgr->addSubordinate(newSub);
                std::cout << "Сотрудник добавлен в подчинённые.\n";
            }
            catch (const NotFoundException& ex) { std::cout << "Ошибка: " << ex.what() << "\n"; }
            break;
        }
        case 8: {
            int id = readInt("Введите ID подчинённого для удаления: ");
            mgr->removeSubordinate(id);
            std::cout << "Подчинённый удалён (если он был в списке).\n";
            break;
        }
        case 0: running = false; break;
        }
    }
}

// МЕНЮ СОТРУДНИКА
inline void printMenuEmployee(Employee* me) {
    std::cout << "\n=== МЕНЮ СОТРУДНИКА (" << me->getFullName() << ") ===\n"
        << "  1. Мой профиль (просмотр)\n"
        << "  2. Редактировать профиль (ФИО, контакты)\n"
        << "  3. Сохранить в файл\n"
        << "  4. Загрузить из файла\n"
        << "  0. Выход\n"
        << "====================================\n";
}
inline void menuEmployee(User* currentUser, Repository<Position>& positions,
    Repository<Employee>& employees, Repository<Candidate>& candidates,
    Repository<User>& users) {
    Employee* me = nullptr;
    try { me = employees.findById(currentUser->getPersonId()); }
    catch (...) {}

    if (!me) {
        std::cout << "Ошибка: ваш аккаунт не привязан к карточке сотрудника.\n";
        return;
    }

    bool running = true;
    while (running) {
        printMenuEmployee(me);
        int choice = readInt("Выбор: ", 0, 4);

        switch (choice) {
        case 1:
            printEmployeeDetails(me);
            break;
        case 2:
            editMyProfile(me);
            break;
        case 3: {
            try {
                Storage::saveAll("data_", positions, employees, candidates, users);
                std::cout << "Данные сохранены.\n";
            }
            catch (const std::exception& ex) { std::cout << "Ошибка: " << ex.what() << "\n"; }
            break;
        }
        case 4: {
            try {
                Storage::loadAll("data_", positions, employees, candidates, users);
                // ВАЖНО: после загрузки старый указатель me удалён! Ищем себя заново.
                try { me = employees.findById(currentUser->getPersonId()); }
                catch (...) { std::cout << "Ошибка: ваша карточка была удалена из базы.\n"; return; }
                std::cout << "Данные загружены.\n";
            }
            catch (const std::exception& ex) { std::cout << "Ошибка: " << ex.what() << "\n"; }
            break;
        }
        case 0:
            running = false;
            break;
        }
    }
}