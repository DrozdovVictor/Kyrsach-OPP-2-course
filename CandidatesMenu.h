#include<iostream>

#include"Classes.h"
#include"Utilities.h"

using namespace kyrsach;

inline std::string gradeToStr(int g);

inline void candChangeStatus(Candidate* c) {
    int status = readInt(
        "Статус (0-новый, 1-собеседование, 2-оффер, 3-отказ, -1-отмена): ",
        -1, CAND_REJECTED);
    if (status == -1) return;

    try {
        c->setStatus(status);
        std::cout << "Статус изменён.\n";
    }
    catch (const ValidationException& ex) {
        std::cout << "Ошибка: " << ex.what() << "\n";
    }
}
inline void candChangeResume(Candidate* c) {
    std::string r = readLine("Новое резюме: ");
    if (r.empty()) {
        std::cout << "Резюме не может быть пустым.\n";
        return;
    }
    c->setResume(r);
    std::cout << "Резюме обновлено.\n";
}
inline void candAssignPosition(Candidate* c, Repository<Position>& positions) {
    if (positions.empty()) {
        std::cout << "Нет должностей. Сначала создайте их в разделе «Должности».\n";
        return;
    }
    std::vector<Position*> list = positions.getAll();

    // Табличный вывод
    Table t({ "#", "Название", "Грейд" });
    for (int i = 0; i < static_cast<int>(list.size()); ++i) {
        t.addRow({ std::to_string(i + 1), list[i]->getTitle(), gradeToStr(list[i]->getGrade()) });
    }
    t.print();

    int idx = readInt("Выберите номер (0-отмена): ", 0, static_cast<int>(list.size()));
    if (idx == 0) return;

    c->setDesiredPosition(list[idx - 1]);
    std::cout << "Желаемая должность назначена: " << list[idx - 1]->getTitle() << "\n";
}
inline void candPrintDetails(Candidate* c) {
    Table t({ "Параметр", "Значение" });
    t.addRow({ "ID", std::to_string(c->getId()) });
    t.addRow({ "ФИО", c->getFullName() });
    t.addRow({ "Дата рождения", formatDate(c->getBirthDay()) });
    t.addRow({ "Телефон", c->getContacts().phone });
    t.addRow({ "Email", c->getContacts().email });

    std::string statusStr = (c->getStatus() == CAND_NEW) ? "Новый" :
        (c->getStatus() == CAND_INTERVIEW) ? "Собеседование" :
        (c->getStatus() == CAND_OFFERED) ? "Оффер" : "Отказ";
    t.addRow({ "Статус", statusStr });
    t.addRow({ "Резюме", c->getResume() });

    Position* p = c->getDesiredPosition();
    t.addRow({ "Желаемая должность", p ? p->getTitle() : "-" });

    std::cout << "\n--- Карточка кандидата ---\n";
    t.print();
}

inline void printCandidatesMenu() {
    std::cout << "\n--- КАНДИДАТЫ ---\n"
        << "  1. Создать\n"
        << "  2. Редактировать\n"
        << "  3. Удалить\n"
        << "  4. Показать всех\n"
        << "  5. Поиск\n"
        << "  6. Фильтр\n"
        << "  7. Сортировка\n"
        << "  8. Показать подробную информацию\n"
        << "  0. Назад\n"
        << "-----------------\n";
}
// Создание кандидата
inline Candidate* createCandidateInteractive(Repository<Candidate>& candidates) {
    std::cout << "\n--- Создание кандидата ---\n";

    std::string name;
    do {
        name = readLine("ФИО: ");
        if (name.empty())
            std::cout << "ФИО не может быть пустым.\n";
    } while (name.empty());

    Date birth = readDate("Дата рождения");
    ContactInfo contacts = readContactInfo("Контакты");

    std::string resume;
    do {
        resume = readLine("Резюме (кратко): ");
        if (resume.empty())
            std::cout << "Резюме не может быть пустым.\n";
    } while (resume.empty());

    int status = readInt(
        "Статус (0-новый, 1-собеседование, 2-оффер, 3-отказ): ",
        CAND_NEW, CAND_REJECTED);

    int newId = candidates.getNextAvailableId();
    Candidate* c = EmployeeFactory::createCandidate(newId, name, birth, contacts);
    c->setResume(resume);
    c->setStatus(status);
    return c;
}
// Редактирование кандидата
inline void editCandidate(Candidate* c, Repository<Position>& positions) {
    bool running = true;
    while (running) {
        clearConsole();
        std::cout << "\n--- РЕДАКТИРОВАНИЕ ---\n"
            << "  1. ФИО\n  2. Контакты\n  3. Резюме\n"
            << "  4. Статус\n  5. Желаемая должность\n"
            << "  0. Назад\n----------------------\n";
        int choice = readInt("Выбор: ", 0, 5);

        if (choice == 1) {
            std::string newName = readLine("Новое ФИО (0 - отмена): ");
            if (newName == "0") continue;
            if (newName.empty()) {
                std::cout << "ФИО не может быть пустым.\n";
                continue;
            }
            c->setFullName(newName);
            std::cout << "ФИО успешно изменено.\n";
        }
        else if (choice == 2) {
            editContacts(c);
        }
        else if (choice == 3) {
            std::string newResume = readLine("Новое резюме (0 - отмена): ");
            if (newResume == "0") continue;
            if (newResume.empty()) {
                std::cout << "Резюме не может быть пустым.\n";
                continue;
            }
            c->setResume(newResume);
            std::cout << "Резюме успешно изменено.\n";
        }
        else if (choice == 4) {
            candChangeStatus(c);
        }
        else if (choice == 5) {
            candAssignPosition(c, positions);
        }
        else if (choice == 0) {
            running = false;
        }
    }
}
// Удаление кандидата
inline void deleteCandidate(Repository<Candidate>& candidates) {
    int id = readInt("Введите id кандидата для удаления (0-отмена): ");
    if (id == 0) return;
    try {
        candidates.removeById(id);
        std::cout << "Кандидат удалён.\n";
    }
    catch (const NotFoundException& ex) {
        std::cout << "Ошибка: " << ex.what() << "\n";
    }
}

// Поиск кандидата
inline void searchCandidateMenu(Repository<Candidate>& candidates) {
    bool running = true;
    while (running) {
        clearConsole();
        std::cout << "\n--- ПОИСК КАНДИДАТА ---\n"
            << "  1. Поиск по ID\n"
            << "  2. Поиск по ФИО\n"
            << "  0. Назад\n"
            << "-----------------------\n";
        int choice = readInt("Выбор: ", 0, 2);

        if (choice == 1) {
            int id = readInt("Введите id: ");
            try {
                Candidate* c = candidates.findById(id);
                Table t({ "ID", "ФИО", "Желаемая должность", "Статус" });
                std::string st = (c->getStatus() == CAND_NEW) ? "Новый" : (c->getStatus() == CAND_INTERVIEW) ? "Собеседование" : (c->getStatus() == CAND_OFFERED) ? "Оффер" : "Отказ";
                Position* p = c->getDesiredPosition();
                t.addRow({ std::to_string(c->getId()), c->getFullName(), p ? p->getTitle() : "-", st });
                t.print();
            }
            catch (const NotFoundException&) {
                std::cout << "Кандидат с таким ID не найден.\n";
            }
        }
        else if (choice == 2) {
            std::string query = readLine("Введите ФИО или его часть: ");
            if (query.empty()) continue;

            std::string lowerQuery = toLower(query);

            Table t({ "ID", "ФИО", "Желаемая должность", "Статус" });
            int found = 0;
            for (Candidate* c : candidates.getAll()) {
                if (toLower(c->getFullName()).find(lowerQuery) != std::string::npos) {
                    std::string st = (c->getStatus() == CAND_NEW) ? "Новый" : (c->getStatus() == CAND_INTERVIEW) ? "Собеседование" : (c->getStatus() == CAND_OFFERED) ? "Оффер" : "Отказ";
                    Position* p = c->getDesiredPosition();
                    t.addRow({ std::to_string(c->getId()), c->getFullName(), p ? p->getTitle() : "—", st });
                    found++;
                }
            }
            if (found > 0) t.print();
            else std::cout << "Кандидаты с таким ФИО не найдены.\n";
        }
        else if (choice == 0) {
            running = false;
        }
    }
}

// Фильтр кандидата (по статусу и/или по желаемой должности)
inline void filterCandidatesMenu(Repository<Candidate>& candidates, Repository<Position>& positions) {
    std::cout << "\n--- ФИЛЬТР КАНДИДАТОВ ---\n"
        << "  1. По статусу\n"
        << "  2. По желаемой должности\n"
        << "  3. По статусу и должности\n"
        << "  0. Назад\n"
        << "-------------------------\n";
    int choice = readInt("Выбор: ", 0, 3);
    if (choice == 0) return;

    int statusFilter = -1;
    Position* posFilter = nullptr;

    if (choice == 1 || choice == 3) {
        std::cout << "0-Новый, 1-Собеседование, 2-Оффер, 3-Отказ\n";
        statusFilter = readInt("Статус: ", 0, 3);
    }

    if (choice == 2 || choice == 3) {
        if (positions.empty()) {
            std::cout << "В базе нет должностей.\n";
            return;
        }
        auto posList = positions.getAll();
        Table pt({ "#", "Название" });
        for (int i = 0; i < (int)posList.size(); ++i) {
            pt.addRow({ std::to_string(i + 1), posList[i]->getTitle() });
        }
        pt.print();
        int pIdx = readInt("Выберите номер должности (0-любая): ", 0, posList.size());
        if (pIdx > 0) posFilter = posList[pIdx - 1];
    }

    std::vector<Candidate*> list = candidates.getAll();
    std::sort(list.begin(), list.end(), [](Candidate* a, Candidate* b) { return a->getId() < b->getId(); });

    Table t({ "ID", "ФИО", "Желаемая должность", "Статус" });
    int found = 0;

    for (Candidate* c : list) {
        bool matchStatus = (statusFilter == -1) || (c->getStatus() == statusFilter);
        bool matchPos = (posFilter == nullptr) || (c->getDesiredPosition() == posFilter);

        if (matchStatus && matchPos) {
            std::string st = (c->getStatus() == CAND_NEW) ? "Новый" : (c->getStatus() == CAND_INTERVIEW) ? "Собеседование" : (c->getStatus() == CAND_OFFERED) ? "Оффер" : "Отказ";
            Position* p = c->getDesiredPosition();
            t.addRow({ std::to_string(c->getId()), c->getFullName(), p ? p->getTitle() : "-", st });
            found++;
        }
    }
    if (found > 0) t.print();
    else std::cout << "Кандидатов по заданным критериям не найдено.\n";
}

// Сортировка кандидатов по статусу
inline void sortCandidatesMenu(Repository<Candidate>& candidates) {
    std::cout << "\n--- СОРТИРОВКА КАНДИДАТОВ ---\n"
        << "  1. Статус по возрастанию (Новый -> Собеседование -> Оффер -> Отказ)\n"
        << "  2. Статус по убыванию (Отказ -> Оффер -> Собеседование -> Новый)\n"
        << "  0. Назад\n"
        << "-----------------------------\n";
    int choice = readInt("Выбор: ", 0, 2);
    if (choice == 0) return;

    std::vector<Candidate*> list = candidates.getAll();
    std::sort(list.begin(), list.end(), [choice](Candidate* a, Candidate* b) {
        if (choice == 1) return a->getStatus() < b->getStatus();
        else return a->getStatus() > b->getStatus();
        });

    Table t({ "ID", "ФИО", "Желаемая должность", "Статус" });
    for (Candidate* c : list) {
        std::string st = (c->getStatus() == CAND_NEW) ? "Новый" :
            (c->getStatus() == CAND_INTERVIEW) ? "Собеседование" :
            (c->getStatus() == CAND_OFFERED) ? "Оффер" : "Отказ";
        Position* p = c->getDesiredPosition();
        t.addRow({ std::to_string(c->getId()), c->getFullName(), p ? p->getTitle() : "-", st });
    }
    t.print();
}

inline void candidatesMenu(Repository<Candidate>& candidates,
    Repository<Position>& positions) {
    bool running = true;
    while (running) {
        clearConsole();
        printCandidatesMenu();
        int choice = readInt("Выбор: ", 0, 8);

        switch (choice) {
        case 1: {
            try {
                Candidate* c = createCandidateInteractive(candidates);
                std::cout << "\nСоздан:\n  " << *c;
                candidates.add(c);
                std::cout << "  Кандидат добавлен в систему.\n";
            }
            catch (const ValidationException& ex) {
                std::cout << "Ошибка: " << ex.what() << "\n";
            }
            break;
        }
        case 2: {
            int id = readInt("Введите id кандидата для редактирования (0-отмена): ");
            if (id == 0) return;
            try {
                Candidate* c = candidates.findById(id);
                std::cout << "\nВыбран кандидат:\n  " << *c;
                editCandidate(c, positions);
            }
            catch (const NotFoundException& ex) {
                std::cout << "Ошибка: " << ex.what() << "\n";
            }
            break;
        }
        case 3: {
            deleteCandidate(candidates);
            break;
        }
        case 4: {
            std::cout << "\n=== Список кандидатов ===\n";
            printCandidatesTable(candidates);
            break;
        }
        case 5: {
            searchCandidateMenu(candidates);
            break;
        }
        case 6: { 
            filterCandidatesMenu(candidates, positions); 
            break; 
        }
        case 7: {
            sortCandidatesMenu(candidates); 
            break;
        }
        case 8: {
            int id = readInt("Введите id кандидата (0-отмена): ");
            if (id == 0) return;
            try {
                Candidate* c = candidates.findById(id);
                candPrintDetails(c);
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

void menuCandidateOperations(Repository<Candidate>& candidates,
    Repository<Position>& positions);