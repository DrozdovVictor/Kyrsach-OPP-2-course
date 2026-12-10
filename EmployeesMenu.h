#include<iostream>

#include"Classes.h"
#include"Utilities.h"

using namespace kyrsach;

inline std::string gradeToStr(int g) {
    if (g == GRADE_JUNIOR) return "Junior";
    if (g == GRADE_MIDDLE) return "Middle";
    if (g == GRADE_SENIOR) return "Senior";
    if (g == GRADE_LEAD)   return "Lead";
    return "Неизвестно";
}

inline void printCreateEmployeeMenu() {
    std::cout << "\n--- СОЗДАТЬ СОТРУДНИКА ---\n"
        << "  1. Разработчик\n"
        << "  2. Менеджер\n"
        << "  3. HR-специалист\n"
        << "  0. Назад\n"
        << "--------------------------\n";
}
// Создание сотрудника
inline Developer* createDeveloperInteractive(Repository<Employee>& employees) {
    std::cout << "\n--- Создание разработчика ---\n";

    std::string name;
    do {
        name = readLine("ФИО: ");
        if (name.empty())
            std::cout << "ФИО не может быть пустым.\n";
    } while (name.empty());

    Date birth = readDate("Дата рождения");
    ContactInfo contacts = readContactInfo("Контакты");
    Date hire = readHireDate("Дата найма", birth);
    int grade = readInt(
        "Грейд (0-джуниор, 1-мидл, 2-сеньор, 3-лид): ",
        GRADE_JUNIOR, GRADE_LEAD);

    int newId = employees.getNextAvailableId();
    Developer* dev = EmployeeFactory::createDeveloper(newId,
        name, birth, contacts, hire, grade);
    return dev;
}
inline Manager* createManagerInteractive(Repository<Employee>& employees) {
    std::cout << "\n--- Создание менеджера ---\n";

    std::string name;
    do {
        name = readLine("ФИО: ");
        if (name.empty())
            std::cout << "ФИО не может быть пустым.\n";
    } while (name.empty());

    Date birth = readDate("Дата рождения");
    ContactInfo contacts = readContactInfo("Контакты");
    Date hire = readHireDate("Дата найма", birth);
    int grade = readInt(
        "Грейд (0-джуниор, 1-мидл, 2-сеньор, 3-лид): ",
        GRADE_JUNIOR, GRADE_LEAD);

    int newId = employees.getNextAvailableId();
    Manager* m = EmployeeFactory::createManager(
        newId, name, birth, contacts, hire, grade);
    return m;
}
inline HRSpecialist* createHRInteractive(Repository<Employee>& employees) {
    std::cout << "\n--- Создание HR-специалиста ---\n";

    std::string name;
    do {
        name = readLine("ФИО: ");
        if (name.empty())
            std::cout << "ФИО не может быть пустым.\n";
    } while (name.empty());

    Date birth = readDate("Дата рождения");
    ContactInfo contacts = readContactInfo("Контакты");
    Date hire = readHireDate("Дата найма", birth);
    int grade = readInt(
        "Грейд (0-джуниор, 1-мидл, 2-сеньор, 3-лид): ",
        GRADE_JUNIOR, GRADE_LEAD);

    int newId = employees.getNextAvailableId();
    return EmployeeFactory::createHR(newId, name, birth, contacts, hire, grade);
}
inline void createEmployeeMenu(Repository<Employee>& employees) {
    bool running = true;
    while (running) {
        printCreateEmployeeMenu();
        int choice = readInt("Выбор: ", 0, 3);

        switch (choice) {
        case 1: {
            try {
                Developer* d = createDeveloperInteractive(employees);
                std::cout << "\nСоздан:\n  " << *d;
                employees.add(d);
                std::cout << "\n  Сотрудник добавлен в систему.\n";
            }
            catch (const ValidationException& ex) {
                std::cout << "Ошибка: " << ex.what() << "\n";
            }
            running = false;
            break;
        }
        case 2: {
            try {
                Manager* m = createManagerInteractive(employees);
                std::cout << "\nСоздан:\n  " << *m;
                employees.add(m);
                std::cout << "  Сотрудник добавлен в систему.\n";
            }
            catch (const ValidationException& ex) {
                std::cout << "Ошибка: " << ex.what() << "\n";
            }
            running = false;
            break;
        }
        case 3: {
            try {
                HRSpecialist* h = createHRInteractive(employees);
                std::cout << "\nСоздан:\n  " << *h;
                employees.add(h);
                std::cout << "\n  Сотрудник добавлен в систему.\n";
            }
            catch (const ValidationException& ex) {
                std::cout << "Ошибка: " << ex.what() << "\n";
            }
            running = false;
            break;
        }
        case 0:
            running = false;
            break;
        }
    }
}

inline void printEmployeeDetails(Employee* e) {
    Table t({ "Параметр", "Значение" });
    t.addRow({ "ID", std::to_string(e->getId()) });
    t.addRow({ "ФИО", e->getFullName() });
    t.addRow({ "Дата рождения", formatDate(e->getBirthDay()) });
    t.addRow({ "Телефон", e->getContacts().phone });
    t.addRow({ "Email", e->getContacts().email });
 
    Position* p = e->getPosition();
    t.addRow({ "Должность", p ? p->getTitle() : "пусто" });
    t.addRow({ "Дата найма", formatDate(e->getHireDate()) });

    t.addRow({ "Роль", e->getRole() });
    std::string statusStr = (e->getStatus() == STATUS_ACTIVE) ? "Работает" :
        (e->getStatus() == STATUS_VACATION) ? "Отпуск" : "Уволен";
    t.addRow({ "Статус", statusStr });
    t.addRow({ "Обязанности", e->getDuties() });
    t.addRow({ "Грейд", gradeToStr(e->getGrade()) });
    t.addRow({ "Грейд должности", p ? gradeToStr(p->getGrade()) : "пусто" });

    // Специфичные поля через dynamic_cast
    if (auto dev = dynamic_cast<Developer*>(e)) {
        t.addRow({ "Навыков", std::to_string(dev->getSkillsCount()) });
    }
    else if (auto mgr = dynamic_cast<Manager*>(e)) {
        t.addRow({ "Подчинённых", std::to_string(mgr->getSubordinatesCount()) });
    }
    // Блок else if (auto hr = dynamic_cast<HRSpecialist*>(e)) удалён, 
    // так как у HR больше нет специфичных полей для вывода

    std::cout << "\n--- Карточка сотрудника ---\n";
    t.print();
}
inline void changeStatus(Employee* e) {
    int s = readInt("Ввод: 0-работает, 1-отпуск, 2-уволен, -1-отмена: ", -1, 2);
    if (s == -1) return;

    try {
        e->setStatus(s); // Вызывается перегрузка int
        std::cout << "Статус изменён.\n";
    }
    catch (const ValidationException& ex) {
        std::cout << "Ошибка: " << ex.what() << "\n";
    }
}
inline void assignPosition(Employee* e, Repository<Position>& positions) {
    if (positions.empty()) {
        std::cout << "Нет должностей. Сначала создайте их в разделе «Должности».\n";
        return;
    }
    std::vector<Position*> list = positions.getAll();

    Table t({ "#", "Название", "Грейд" });
    for (int i = 0; i < static_cast<int>(list.size()); ++i) {
        t.addRow({ std::to_string(i + 1), list[i]->getTitle(), gradeToStr(list[i]->getGrade()) });
    }
    t.print();

    int idx = readInt("Выберите номер (0-отмена): ", 0, static_cast<int>(list.size()));
    if (idx == 0) return;

    Position* p = list[idx - 1];

    // ПРОВЕРКА ГРЕЙДА
    if (p->getGrade() > e->getGrade()) {
        std::cout << "Внимание! Грейд должности (" << gradeToStr(p->getGrade())
            << ") выше грейда сотрудника (" << gradeToStr(e->getGrade()) << ").\n"
            << "1. Всё равно назначить\n2. Отмена\n";
        int confirm = readInt("Выбор: ", 1, 2);
        if (confirm == 2) return;
    }

    e->setPosition(p);
    std::cout << "Должность назначена.\n";
}

// Для всех сотрудников в их аккаунтах
inline void editMyProfile(Employee* e) {
    bool running = true;
    while (running) {      
        std::cout << "\n--- РЕДАКТИРОВАНИЕ ПРОФИЛЯ ---\n"
            << "  1. ФИО\n"
            << "  2. Контакты\n"
            << "  0. Назад\n"
            << "------------------------------\n";
        int choice = readInt("Выбор: ", 0, 2);

        if (choice == 1) {
            std::string newName = readLine("Новое ФИО (0 - отмена): ");
            if (newName == "0") continue;
            if (newName.empty()) {
                std::cout << "ФИО не может быть пустым.\n";
                continue;
            }
            e->setFullName(newName);
            std::cout << "ФИО успешно изменено.\n";
        }
        else if (choice == 2) {
            editContacts(e);
        }
        else if (choice == 0) {
            running = false;
        }
    }
}

// Навыки
inline void showSkills(Employee* e) {
    const auto& skills = e->getSkills();
    if (skills.empty()) {
        std::cout << "  У сотрудника пока нет навыков.\n";
        return;
    }

    Table t({ "#", "Навык", "Уровень" });
    for (int i = 0; i < (int)skills.size(); ++i) {
        t.addRow({ std::to_string(i + 1), skills[i].name, std::to_string(skills[i].level) });
    }
    t.print();
}
inline void addSkill(Employee* e) {
    std::string name;
    do {
        name = readLine("Название навыка (0 - отмена): ");
        if (name == "0") return;
        if (name.empty()) std::cout << "Название не может быть пустым.\n";
    } while (name.empty());

    int level = readInt("Уровень (1-5): ", 1, 5);
    try {
        e->addSkill(Skill{ name, level });
        std::cout << "Навык добавлен (всего навыков: " << e->getSkillsCount() << ").\n";
    }
    catch (const ValidationException& ex) {
        std::cout << "Ошибка: " << ex.what() << "\n";
    }
}
inline void editSkill(Employee* e) {
    auto& skills = const_cast<std::vector<Skill>&>(e->getSkills());
    if (skills.empty()) {
        std::cout << "Нет навыков для редактирования.\n";
        return;
    }

    int idx = readInt("Выберите номер навыка (0-отмена): ", 0, skills.size());
    if (idx == 0) return;

    Skill& s = skills[idx - 1];

    // Меняем название (Enter - оставить)
    std::string newName = readLine("Новое название (" + s.name + ", Enter - оставить): ");
    if (!newName.empty()) {
        s.name = newName;
    }

    // Меняем уровень (-1 - оставить)
    int newLevel = readInt("Новый уровень (" + std::to_string(s.level) + ", -1 - оставить): ", -1, 5);
    if (newLevel != -1) {
        s.level = newLevel;
    }

    std::cout << "Навык успешно обновлён.\n";
}
inline void deleteSkill(Employee* e) {
    auto& skills = const_cast<std::vector<Skill>&>(e->getSkills());
    if (skills.empty()) {
        std::cout << "Нет навыков для удаления.\n";
        return;
    }

    int idx = readInt("Выберите номер навыка для удаления (0-отмена): ", 0, skills.size());
    if (idx == 0) return;

    skills.erase(skills.begin() + (idx - 1));
    std::cout << "Навык удалён.\n";
}
inline void sortSkills(Employee* e) {
    auto skills = e->getSkills();
    if (skills.empty()) {
        std::cout << "  У сотрудника пока нет навыков.\n";
        return;
    }

    std::cout << "\n--- СОРТИРОВКА НАВЫКОВ ---\n"
        << "  1. По возрастанию уровня\n"
        << "  2. По убыванию уровня\n"
        << "  0. Отмена\n"
        << "--------------------------\n";
    int choice = readInt("Выбор: ", 0, 2);

    if (choice == 1) {
        std::sort(skills.begin(), skills.end(), [](const Skill& a, const Skill& b) {
            return a.level < b.level;
            });
    }
    else if (choice == 2) {
        std::sort(skills.begin(), skills.end(), [](const Skill& a, const Skill& b) {
            return a.level > b.level;
            });
    }
    else {
        return;
    }

    Table t({ "#", "Навык", "Уровень" });
    for (int i = 0; i < (int)skills.size(); ++i) {
        t.addRow({ std::to_string(i + 1), skills[i].name, std::to_string(skills[i].level) });
    }
    t.print();
}

// Manager: добавить подчинённого
inline void showSubordinates(Employee* e) {
    Manager* m = dynamic_cast<Manager*>(e);
    if (!m) return;
    const auto& subs = m->getSubordinates();
    if (subs.empty()) {
        std::cout << "Нет подчинённых.\n";
        return;
    }
    Table t({ "ID", "ФИО", "Роль", "Должность", "Статус" });
    for (Employee* sub : subs) {
        std::string st = (sub->getStatus() == STATUS_ACTIVE) ? "Работает" :
            (sub->getStatus() == STATUS_VACATION) ? "Отпуск" : "Уволен";
        Position* p = sub->getPosition();
        t.addRow({ std::to_string(sub->getId()), sub->getFullName(), sub->getRole(), p ? p->getTitle() : "—", st });
    }
    t.print();
}
inline void addSubordinate(Employee* e, Repository<Employee>& employees) {
    // 1) Полиморфная проверка права
    if (!e->canManage()) {
        std::cout << "Этот сотрудник не может управлять подчинёнными.\n";
        return;
    }

    // 2) Приведение к Manager — теперь точно безопасно,
    //    потому что canManage() == true только у Manager
    Manager* mgr = dynamic_cast<Manager*>(e);
    if (mgr == nullptr) {
        // сюда попасть невозможно, пока canManage override только в Manager
        std::cout << "Внутренняя ошибка: canManage()==true, но тип не Manager.\n";
        return;
    }

    int id = readInt("id подчинённого (0-отмена): ");
    if (id == 0) return;

    Employee* sub = nullptr;
    try {
        sub = employees.findById(id);
    }
    catch (const NotFoundException& ex) {
        std::cout << "Ошибка: " << ex.what() << "\n";
        return;
    }
    if (sub == e) {
        std::cout << "Нельзя быть подчинённым у себя.\n";
        return;
    }

    // Подчинённым может быть только разработчик
    if (dynamic_cast<Developer*>(sub) == nullptr) {
        std::cout << "Ошибка: подчинёнными могут быть только разработчики.\n";
        return;
    }

    mgr->addSubordinate(sub);
    std::cout << "Подчинённый добавлен (всего: "
        << mgr->getSubordinatesCount() << ").\n";
}
inline void removeSubordinate(Employee* e) {
    Manager* m = dynamic_cast<Manager*>(e);
    if (!m) return;
    if (m->getSubordinates().empty()) return;

    int id = readInt("Введите id подчинённого для удаления (0-отмена): ");
    if (id == 0) return;
    m->removeSubordinate(id);
    std::cout << "Подчинённый удалён (если он был в списке).\n";
}

// HR: превратить кандидата в сотрудника
inline void hireCandidate(Repository<Employee>& employees, Repository<Candidate>& candidates, Repository<Position>& positions) {
    if (candidates.empty()) {
        std::cout << "В базе нет кандидатов.\n";
        return;
    }

    // Выводим таблицу всех кандидатов
    Table t({ "ID", "ФИО", "Желаемая должность", "Грейд", "Статус" });
    for (Candidate* c : candidates.getAll()) {
        std::string st = (c->getStatus() == CAND_NEW) ? "Новый" :
            (c->getStatus() == CAND_INTERVIEW) ? "Собеседование" :
            (c->getStatus() == CAND_OFFERED) ? "Оффер" : "Отказ";

        Position* p = c->getDesiredPosition();

        // Вычисляем грейд должности
        std::string gradeStr = p ? gradeToStr(p->getGrade()) : "—";

        t.addRow({
            std::to_string(c->getId()),
            c->getFullName(),
            p ? p->getTitle() : "—",
            gradeStr,
            st
            });
    }
    t.print();

    int id = readInt("Введите id кандидата для найма (0-отмена): ");
    if (id == 0) return;

    Candidate* c = nullptr;
    try {
        c = candidates.findById(id);
    }
    catch (const NotFoundException& ex) {
        std::cout << "Ошибка: " << ex.what() << "\n";
        return;
    }

    std::cout << "\nКем будет работать " << c->getFullName() << " в компании?\n"
        << "  1. Разработчик\n"
        << "  2. Менеджер\n"
        << "  3. HR-специалист\n";
    int role = readInt("Выбор: ", 1, 3);

    Date today = readHireDate("Дата найма", c->getBirthDay());
    Employee* newEmp = nullptr;
    int newId = employees.getNextAvailableId();

    // Создаем сотрудника в зависимости от роли
    switch (role) {
    case 1: {
        int grade = readInt("Уровень (0-джуниор, 1-мидл, 2-сеньор, 3-лид): ", GRADE_JUNIOR, GRADE_LEAD);
        newEmp = EmployeeFactory::createDeveloper(newId, c->getFullName(), c->getBirthDay(), c->getContacts(), today, grade);
        break;
    }
    case 2: {
        // По умолчанию ставим грейд джуниор, админ/HR потом поднимет
        newEmp = EmployeeFactory::createManager(newId, c->getFullName(), c->getBirthDay(), c->getContacts(), today, GRADE_JUNIOR);
        break;
    }
    case 3: {
        newEmp = EmployeeFactory::createHR(newId, c->getFullName(), c->getBirthDay(), c->getContacts(), today, GRADE_JUNIOR);
        break;
    }
    }

    // Назначаем должность с проверкой грейда
    if (c->getDesiredPosition() != nullptr) {
        Position* p = c->getDesiredPosition();
        if (p->getGrade() > newEmp->getGrade()) {
            std::cout << "Внимание! Грейд желаемой должности (" << gradeToStr(p->getGrade())
                << ") выше грейда кандидата (" << gradeToStr(newEmp->getGrade()) << ").\n"
                << "1. Всё равно назначить\n2. Оставить без должности\n";
            int confirm = readInt("Выбор: ", 1, 2);
            if (confirm == 1) {
                newEmp->setPosition(p);
            }
        }
        else {
            newEmp->setPosition(p);
        }
    }

    employees.add(newEmp);
    candidates.removeById(id); // Удаляем из кандидатов

    std::cout << "Кандидат успешно принят на работу как " << newEmp->getRole() << "!\n";
    std::cout << "Создан сотрудник #" << newEmp->getId() << " (удалён из кандидатов).\n";
}

// Специфические операции
inline void employeeOperationsMenu(Repository<Employee>& employees,
    Repository<Position>& positions, Repository<Candidate>& candidates) {
    int id = readInt("Введите id сотрудника (0-отмена): ");
    if (id == 0) return;

    Employee* e = nullptr;
    try { e = employees.findById(id); }
    catch (const NotFoundException& ex) { std::cout << "Ошибка: " << ex.what() << "\n"; return; }

    std::cout << "\nВыбран сотрудник:\n  " << *e << "\n";

    Developer* dev = dynamic_cast<Developer*>(e);
    Manager* mgr = dynamic_cast<Manager*>(e);
    HRSpecialist* hr = dynamic_cast<HRSpecialist*>(e);

    bool running = true;
    while (running) {
        std::cout << "\n--- СПЕЦИФИЧНЫЕ ОПЕРАЦИИ ---\n";

        int next = 1;
        int optAddSkill = -1, optEditSkill = -1, optDelSkill = -1, optShowSkill = -1, optSortSkill = -1;
        int optAddSub = -1, optShowSub = -1, optDelSub = -1;
        int optHire = -1;

        if (dev) {
            std::cout << "  " << next << ". Добавить навык\n"; optAddSkill = next++;
            std::cout << "  " << next << ". Редактировать навык\n"; optEditSkill = next++;
            std::cout << "  " << next << ". Удалить навык\n"; optDelSkill = next++;
            std::cout << "  " << next << ". Показать навыки\n"; optShowSkill = next++;
            std::cout << "  " << next << ". Сортировка навыков\n"; optSortSkill = next++;
        }
        if (mgr) {
            std::cout << "  " << next << ". Добавить подчинённого\n"; optAddSub = next++;
            std::cout << "  " << next << ". Удалить подчинённого\n"; optDelSub = next++;
            std::cout << "  " << next << ". Показать подчинённых\n"; optShowSub = next++;
        }
        if (hr) {
            std::cout << "  " << next << ". Нанять кандидата\n"; optHire = next++;
        }

        std::cout << "  0. Назад\n----------------------------\n";
        int choice = readInt("Выбор: ", 0, next - 1);

        if (choice == optAddSkill) addSkill(e);
        else if (choice == optEditSkill) editSkill(e);
        else if (choice == optDelSkill) deleteSkill(e);
        else if (choice == optShowSkill) showSkills(e);
        else if (choice == optSortSkill) sortSkills(e);
        else if (choice == optAddSub) addSubordinate(e, employees);
        else if (choice == optShowSub) showSubordinates(e);
        else if (choice == optDelSub) removeSubordinate(e);
        else if (choice == optHire) hireCandidate(employees, candidates, positions);
        else if (choice == 0) running = false;
    }
}

// Редактирование сотрудника
inline void editEmployee(Employee* e, Repository<Position>& positions) {
    bool running = true;
    while (running) {     
        std::cout << "\n--- РЕДАКТИРОВАНИЕ ---\n"
            << "  1. ФИО\n"
            << "  2. Контакты\n"
            << "  3. Статус\n"
            << "  4. Должность\n"
            << "  5. Грейд\n"
            << "  0. Назад\n"
            << "----------------------\n";

        int choice = readInt("Выбор: ", 0, 5);

        switch (choice) {
        case 1: {
            std::string newName = readLine("Новое ФИО (0 - отмена): ");
            if (newName == "0") break;
            if (newName.empty()) {
                std::cout << "ФИО не может быть пустым.\n";
                break;
            }
            e->setFullName(newName);
            std::cout << "ФИО успешно изменено.\n";
            break;
        }
        case 2: {
            editContacts(e);
            break;
        }
        case 3: {
            changeStatus(e);
            break;
        }
        case 4: {
            assignPosition(e, positions); // Проверка грейда будет внутри этой функции
            break;
        }
        case 5: {
            int g = readInt("Новый грейд (0-джуниор, 1-мидл, 2-сеньор, 3-лид, -1-отмена): ", -1, GRADE_LEAD);
            if (g != -1) {
                // ПРОВЕРКА: если есть должность, нельзя ставить грейд ниже её грейда
                Position* pos = e->getPosition();
                if (pos != nullptr && g < pos->getGrade()) {
                    std::cout << "Ошибка: нельзя понизить грейд ниже грейда текущей должности ("
                        << gradeToStr(pos->getGrade()) << ").\n";
                    break; // Выходим из switch, не меняя грейд
                }

                e->setGrade(g);
                std::cout << "Грейд обновлён.\n";
            }
            break;
        }
        case 0: {
            running = false;
            break;
        }
        }
    }
}
// Удаление сотрудника
inline void deleteEmployee(Repository<Employee>& employees) {
    int id = readInt("Введите id сотрудника для удаления (0-отмена): ");
    if (id == 0) return;

    try {
        // 1. Проверяем, существует ли такой сотрудник
        employees.findById(id);

        // 2. Убираем его из подчинённых у всех менеджеров
        for (Employee* e : employees.getAll()) {
            if (auto mgr = dynamic_cast<Manager*>(e)) {
                mgr->removeSubordinate(id);
            }
        }

        // 3. Удаляем из репозитория (Repository сам вызовет delete)
        employees.removeById(id);
        std::cout << "Сотрудник удалён.\n";
    }
    catch (const NotFoundException& ex) {
        std::cout << "Ошибка: " << ex.what() << "\n";
    }
}

// Поиск сотрудника
inline void searchEmployeeMenu(Repository<Employee>& employees) {
    bool running = true;
    while (running) {
        std::cout << "\n--- ПОИСК СОТРУДНИКА ---\n"
            << "  1. Поиск по ID\n"
            << "  2. Поиск по ФИО\n"
            << "  0. Назад\n"
            << "------------------------\n";
        int choice = readInt("Выбор: ", 0, 2);

        if (choice == 1) {
            int id = readInt("Введите id: ");
            try {
                Employee* e = employees.findById(id);
                Table t({ "ID", "ФИО", "Роль", "Грейд", "Должность", "Грейд дол.", "Статус" });
                std::string st = (e->getStatus() == STATUS_ACTIVE) ? "Работает" : (e->getStatus() == STATUS_VACATION) ? "Отпуск" : "Уволен";
                Position* p = e->getPosition();
                t.addRow({
                    std::to_string(e->getId()),
                    e->getFullName(),
                    e->getRole(),
                    gradeToStr(e->getGrade()),
                    p ? p->getTitle() : "—",
                    p ? gradeToStr(p->getGrade()) : "—",
                    st
                    });
                t.print();
            }
            catch (const NotFoundException&) {
                std::cout << "Сотрудник с таким ID не найден.\n";
            }
        }
        else if (choice == 2) {
            std::string query = readLine("Введите ФИО или его часть: ");
            if (query.empty()) continue;

            std::string lowerQuery = toLower(query);

            Table t({ "ID", "ФИО", "Роль", "Грейд", "Должность", "Грейд дол.", "Статус" });
            int found = 0;
            for (Employee* e : employees.getAll()) {
                if (toLower(e->getFullName()).find(lowerQuery) != std::string::npos) {
                    std::string st = (e->getStatus() == STATUS_ACTIVE) ? "Работает" : (e->getStatus() == STATUS_VACATION) ? "Отпуск" : "Уволен";
                    Position* p = e->getPosition();
                    t.addRow({
                        std::to_string(e->getId()),
                        e->getFullName(),
                        e->getRole(),
                        gradeToStr(e->getGrade()),
                        p ? p->getTitle() : "—",
                        p ? gradeToStr(p->getGrade()) : "—",
                        st
                        });
                    found++;
                }
            }
            if (found > 0) t.print();
            else std::cout << "Сотрудники с таким ФИО не найдены.\n";
        }
        else if (choice == 0) {
            running = false;
        }
    }
}

// Фильтр сотрудников (по статусу и/или по роли)
inline void filterEmployeesMenu(Repository<Employee>& employees) {
    std::cout << "\n--- ФИЛЬТР СОТРУДНИКОВ ---\n"
        << "  1. По роли\n"
        << "  2. По статусу\n"
        << "  3. По роли и статусу\n"
        << "  0. Назад\n"
        << "--------------------------\n";
    int choice = readInt("Выбор: ", 0, 3);
    if (choice == 0) return;

    int roleFilter = -1; // -1 значит "любой"
    int statusFilter = -1;

    if (choice == 1 || choice == 3) {
        std::cout << "Выберите роль: 1-Разработчик, 2-Менеджер, 3-HR-специалист\n";
        roleFilter = readInt("Роль: ", 1, 3);
    }
    if (choice == 2 || choice == 3) {
        std::cout << "Выберите статус: 0-Работает, 1-Отпуск, 2-Уволен\n";
        statusFilter = readInt("Статус: ", 0, 2);
    }

    std::vector<Employee*> list = employees.getAll();
    std::sort(list.begin(), list.end(), [](Employee* a, Employee* b) { return a->getId() < b->getId(); });

    Table t({ "ID", "ФИО", "Роль", "Грейд", "Должность", "Грейд дол.", "Статус" });
    int found = 0;

    for (Employee* e : list) {
        bool matchRole = (roleFilter == -1);
        if (!matchRole) {
            if (roleFilter == 1 && dynamic_cast<Developer*>(e)) matchRole = true;
            else if (roleFilter == 2 && dynamic_cast<Manager*>(e)) matchRole = true;
            else if (roleFilter == 3 && dynamic_cast<HRSpecialist*>(e)) matchRole = true;
        }

        bool matchStatus = (statusFilter == -1) || (e->getStatus() == statusFilter);

        if (matchRole && matchStatus) {
            std::string st = (e->getStatus() == STATUS_ACTIVE) ? "Работает" : (e->getStatus() == STATUS_VACATION) ? "Отпуск" : "Уволен";
            Position* p = e->getPosition();
            t.addRow({
                std::to_string(e->getId()),
                e->getFullName(),
                e->getRole(),
                gradeToStr(e->getGrade()),
                p ? p->getTitle() : "-",
                p ? gradeToStr(p->getGrade()) : "-",
                st
                });
            found++;
        }
    }
    if (found > 0) t.print();
    else std::cout << "Сотрудников по заданным критериям не найдено.\n";
}

// Сортировка сотрудников по статусу
// Разработчиков по грейду
inline void sortEmployeesMenu(Repository<Employee>& employees) {
    std::cout << "\n--- СОРТИРОВКА СОТРУДНИКОВ ---\n"
        << "  1. Статус по возрастанию (Работает -> Отпуск -> Уволен)\n"
        << "  2. Статус по убыванию (Уволен -> Отпуск -> Работает)\n"
        << "  3. Грейд по возрастанию (Junior -> Middle -> Senior -> Lead)\n"
        << "  4. Грейд по убыванию (Lead -> Senior -> Middle -> Junior)\n"
        << "  0. Назад\n"
        << "------------------------------\n";

    int choice = readInt("Выбор: ", 0, 4);
    if (choice == 0) return;

    std::vector<Employee*> list = employees.getAll();

    if (choice == 1 || choice == 2) {
        std::sort(list.begin(), list.end(), [choice](Employee* a, Employee* b) {
            if (choice == 1) return a->getStatus() < b->getStatus();
            else return a->getStatus() > b->getStatus();
            });
    }
    else if (choice == 3 || choice == 4) {
        std::sort(list.begin(), list.end(), [choice](Employee* a, Employee* b) {
            if (choice == 3) return a->getGrade() < b->getGrade();
            else return a->getGrade() > b->getGrade();
            });
    }

    // Добавляем столбец "Грейд" в таблицу для наглядности
    Table t({ "ID", "ФИО", "Роль", "Грейд", "Должность", "Грейд дол.", "Статус" });
    for (Employee* e : list) {
        std::string st = (e->getStatus() == STATUS_ACTIVE) ? "Работает" :
            (e->getStatus() == STATUS_VACATION) ? "Отпуск" : "Уволен";

        Position* p = e->getPosition();
        std::string posStr = p ? p->getTitle() : "-";
        std::string posGradeStr = p ? gradeToStr(p->getGrade()) : "-";

        t.addRow({
            std::to_string(e->getId()),
            e->getFullName(),
            e->getRole(),
            gradeToStr(e->getGrade()),
            posStr,
            posGradeStr,
            st
            });
    }
    t.print();
}

inline void printEmployeesMenu() {
    std::cout << "\n--- СОТРУДНИКИ ---\n"
        << "  1. Создать\n"
        << "  2. Редактировать\n"
        << "  3. Удалить\n"
        << "  4. Показать всех\n"
        << "  5. Поиск\n"
        << "  6. Фильтр\n"
        << "  7. Сортировка\n"
        << "  8. Специфичные операции\n"
        << "  9. Показать подробную информацию\n"
        << "  0. Назад\n"
        << "------------------\n";
}
inline void employeesMenu(Repository<Employee>& employees,
    Repository<Position>& positions, Repository<Candidate>& candidates) {
    bool running = true;
    while (running) {
        
        printEmployeesMenu();
        int choice = readInt("Выбор: ", 0, 9);

        switch (choice) {
        case 1: {
            createEmployeeMenu(employees);
            break;
        }
        case 2: {
            int id = readInt("Введите id сотрудника для редактирования (0-отмена): ");
            if (id == 0) break;
            try {
                Employee* e = employees.findById(id);
                std::cout << "\nВыбран сотрудник:\n  " << *e << "\n";
                editEmployee(e, positions);
            }
            catch (const NotFoundException& ex) {
                std::cout << "Ошибка: " << ex.what() << "\n";
            }
            break;
        }
        case 3: {
            deleteEmployee(employees);
            break;
        }
        case 4: {
            std::cout << "\n=== Список сотрудников ===\n";
            printEmployeesTable(employees);
            break;
        }
        case 5: {
            searchEmployeeMenu(employees);
            break;
        }
        case 6: { 
            filterEmployeesMenu(employees); 
            break; 
        }
        case 7: {
            sortEmployeesMenu(employees); 
            break;
        }
        case 8: {
            employeeOperationsMenu(employees, positions, candidates);
            break;
        }
        case 9: {
            int id = readInt("Введите id сотрудника (0-отмена): ");
            if (id == 0) return;
            try {
                Employee* e = employees.findById(id);
                printEmployeeDetails(e);
            }
            catch (const NotFoundException& ex) {
                std::cout << "Ошибка: " << ex.what() << "\n";
            }
            break;
        }
        case 0: {
            running = false;
            break;
        }
        }
    }
}