#pragma once

// МЕНЮ УПРАВЛЕНИЯ ПОЛЬЗОВАТЕЛЯМИ
inline void createUserInteractive(User* currentUser, Repository<User>& users, Repository<Employee>& employees) {
    std::cout << "\n--- СОЗДАНИЕ ПОЛЬЗОВАТЕЛЯ ---\n";
    std::string login = readLine("Логин: ");
    if (login.empty()) { std::cout << "Логин не может быть пустым.\n"; return; }

    // Проверка на уникальность логина
    for (User* u : users.getAll()) {
        if (u->getLogin() == login) {
            std::cout << "Ошибка: пользователь с таким логином уже существует.\n";
            return;
        }
    }

    std::string pass = readLine("Пароль: ");

    std::cout << "Выберите роль:\n"
        << "  1. HR-специалист\n"
        << "  2. Менеджер\n"
        << "  3. Сотрудник (Разработчик/Дизайнер и т.д.)\n"
        << "  4. Кандидат (если у вас есть их ID)\n";
    int roleChoice = readInt("Выбор (1-4): ", 1, 4);
    int role = (roleChoice == 1) ? ROLE_HR : (roleChoice == 2) ? ROLE_MANAGER : ROLE_EMPLOYEE;

    int personId = -1;
    if (roleChoice <= 3) { // Если это сотрудник
        std::cout << "\nСписок сотрудников:\n";
        Table t({ "ID", "ФИО", "Роль" });
        for (Employee* e : employees.getAll()) {
            t.addRow({ std::to_string(e->getId()), e->getFullName(), e->getRole() });
        }
        t.print();
        personId = readInt("Введите ID сотрудника для привязки: ");

        try { employees.findById(personId); }
        catch (...) { std::cout << "Ошибка: Сотрудник с таким ID не найден.\n"; return; }
    }
    else {
        personId = readInt("Введите ID кандидата: "); // Для простоты не проверяем в репозитории кандидатов
    }

    int newId = users.getNextAvailableId();
    users.add(new User(newId, login, pass, role, personId));
    std::cout << "Пользователь успешно создан! (ID: " << newId << ")\n";
}
inline void editUserInteractive(User* currentUser, Repository<User>& users, Repository<Employee>& employees) {
    int id = readInt("Введите ID пользователя для редактирования (0-отмена): ");
    if (id == 0) return;

    User* target = nullptr;
    try { target = users.findById(id); }
    catch (...) { std::cout << "Пользователь не найден.\n"; return; }

    bool running = true;
    while (running) {
        std::cout << "\n--- РЕДАКТИРОВАНИЕ ПОЛЬЗОВАТЕЛЯ #" << target->getId() << " ---\n"
            << "  1. Логин\n"
            << "  2. Пароль\n"
            << "  3. Роль\n"
            << "  4. Привязка к сотруднику\n"
            << "  0. Назад\n"
            << "---------------------------------\n";
        int choice = readInt("Выбор: ", 0, 4);

        switch (choice) {
        case 1: {
            std::string newLogin = readLine("Новый логин: ");
            if (!newLogin.empty()) {
                target->setLogin(newLogin);
                std::cout << "Логин изменён.\n";
            }
            break;
        }
        case 2: {
            std::string newPass = readLine("Новый пароль: ");
            if (!newPass.empty()) {
                target->setPassword(newPass);
                std::cout << "Пароль изменён.\n";
            }
            break;
        }
        case 3: {
            // ЗАЩИТА АДМИНА
            if (target->getId() == currentUser->getId()) {
                std::cout << "Ошибка: Вы не можете изменить свою роль администратора!\n";
                break; // Выходим из switch, чтобы не менять роль
            }
            std::cout << "  1. HR-специалист\n  2. Менеджер\n  3. Сотрудник\n  4. Администратор\n";
            int r = readInt("Новая роль: ", 1, 4);
            int newRole = (r == 1) ? ROLE_HR : (r == 2) ? ROLE_MANAGER : (r == 3) ? ROLE_EMPLOYEE : ROLE_ADMIN;
            target->setRole(newRole);
            std::cout << "Роль изменена.\n";
            break;
        }
        case 4: {
            if (target->getRole() == ROLE_ADMIN) {
                std::cout << "Администратору не нужна привязка к сотруднику.\n";
                break;
            }
            int pid = readInt("Новый ID сотрудника (-1 - отвязать): ");
            if (pid != -1) {
                try {
                    employees.findById(pid);
                }
                catch (...) {
                    std::cout << "Ошибка: Сотрудник с таким ID не найден.\n";
                    break;
                }
            }
            target->setPersonId(pid);
            std::cout << "Привязка обновлена.\n";
            break;
        }
        case 0: {
            running = false;
            break;
        }
        }
    }
}
inline void deleteUserInteractive(User* currentUser, Repository<User>& users) {
    int id = readInt("Введите ID пользователя для удаления (0-отмена): ");
    if (id == 0) return;

    if (id == currentUser->getId()) {
        std::cout << "Ошибка: Вы не можете удалить самого себя!\n";
        return;
    }

    try {
        users.removeById(id);
        std::cout << "Пользователь удалён.\n";
    }
    catch (...) {
        std::cout << "Пользователь с таким ID не найден.\n";
    }
}
inline void menuUserManagement(User* currentUser, Repository<User>& users, Repository<Employee>& employees) {
    bool running = true;
    while (running) {
        std::cout << "\n=== УПРАВЛЕНИЕ ПОЛЬЗОВАТЕЛЯМИ ===\n";

        // ТАБЛИЧНЫЙ ВЫВОД ПОЛЬЗОВАТЕЛЕЙ
        if (users.empty()) {
            std::cout << "  (список пуст)\n";
        }
        else {
            Table t({ "ID", "Логин", "Пароль", "Роль", "ID Сотрудника" });
            for (User* u : users.getAll()) {
                t.addRow({
                    std::to_string(u->getId()),
                    u->getLogin(),
                    u->getPassword(), // В реальной системе пароли скрывают, но для курсовой можно показать
                    u->getRoleName(),
                    (u->getPersonId() == -1 ? "-" : std::to_string(u->getPersonId()))
                    });
            }
            t.print();
        }

        std::cout << "  1. Создать пользователя\n"
            << "  2. Редактировать пользователя\n"
            << "  3. Удалить пользователя\n"
            << "  0. Назад\n"
            << "==================================\n";
        int choice = readInt("Выбор: ", 0, 3);

        switch (choice) {
        case 1: createUserInteractive(currentUser, users, employees); break;
        case 2: editUserInteractive(currentUser, users, employees); break;
        case 3: deleteUserInteractive(currentUser, users); break;
        case 0: running = false; break;
        }
    }
}

// МЕНЮ АДМИНИСТРАТОРА
inline void printMenuAdmin(User* currentUser) {
    std::cout << "\n=== ГЛАВНОЕ МЕНЮ (АДМИНИСТРАТОР: " << currentUser->getLogin() << ") ===\n"
        << "  1. Сотрудники\n"
        << "  2. Кандидаты\n"
        << "  3. Должности\n"
        << "  4. Отчёты\n"
        << "  5. Управление пользователями\n"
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
        case 5: {
            menuUserManagement(currentUser, users, employees);
            break;
        }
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
        << "  2. Управление кандидатами\n"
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
        << "  1. Мой профиль\n"
        << "  2. Редактировать профиль\n"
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