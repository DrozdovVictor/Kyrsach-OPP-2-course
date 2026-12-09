#pragma once
#include<iostream>

#include"Classes.h"
#include"Repository.h"
#include"Input.h"

using namespace kyrsach;

// Все, кроме уволенных
inline bool isInStaff(Employee* e) {
    return e->getStatus() != STATUS_FIRED;
}

inline void reportByRoles(Repository<Employee>& employees, std::ostream& os = std::cout) {
    int devCount = 0, mgrCount = 0, hrCount = 0;
    for (Employee* e : employees.getAll()) {
        if (!isInStaff(e)) continue;
        if (dynamic_cast<Developer*>(e) != nullptr) ++devCount;
        else if (dynamic_cast<Manager*>(e) != nullptr) ++mgrCount;
        else if (dynamic_cast<HRSpecialist*>(e) != nullptr) ++hrCount;
    }
    int total = devCount + mgrCount + hrCount;

    os << "\n=================================================================\n";
    os << "                           О Т Ч Е Т\n";
    os << "              РАСПРЕДЕЛЕНИЕ СОТРУДНИКОВ ПО РОЛЯМ\n";
    os << "=================================================================\n";

    if (total == 0) {
        os << "  В штате нет сотрудников.\n";
    }
    else {
        Table t({ "Роль", "Количество", "Доля (%)" });

        auto addRow = [&](const std::string& role, int count) {
            if (count == 0) return;
            // Высчитываем процент с точностью до одного знака
            double percent = (static_cast<double>(count) / total) * 100.0;

            // Округляем до 1 знака после запятой (например, 33.3)
            percent = std::round(percent * 10.0) / 10.0;

            t.addRow({ role, std::to_string(count), std::to_string(percent).substr(0, 4) + "%" });
            };

        addRow("Разработчики", devCount);
        addRow("Менеджеры", mgrCount);
        addRow("HR-специалисты", hrCount);
        t.print(os);
    }

    os << "-----------------------------------------------------------------\n";
    os << "  ВСЕГО СОТРУДНИКОВ В ШТАТЕ: " << total << "\n";
    os << "=================================================================\n";
}

inline void reportCandidatesByStatus(Repository<Candidate>& candidates, std::ostream& os = std::cout) {
    int newC = 0, intC = 0, offC = 0, rejC = 0;
    for (Candidate* c : candidates.getAll()) {
        int s = c->getStatus();
        if (s == CAND_NEW)       ++newC;
        else if (s == CAND_INTERVIEW) ++intC;
        else if (s == CAND_OFFERED)   ++offC;
        else if (s == CAND_REJECTED)  ++rejC;
    }
    int total = newC + intC + offC + rejC;

    os << "\n=================================================================\n";
    os << "                           О Т Ч Е Т\n";
    os << "                 ВОРОНКА КАНДИДАТОВ ПО СТАТУСАМ\n";
    os << "=================================================================\n";

    if (total == 0) {
        os << "  В базе нет кандидатов.\n";
    }
    else {
        Table t({ "Статус", "Количество", "Доля (%)" });

        auto addRow = [&](const std::string& status, int count) {
            if (count == 0) return;
            double percent = (static_cast<double>(count) / total) * 100.0;
            percent = std::round(percent * 10.0) / 10.0;
            t.addRow({ status, std::to_string(count), std::to_string(percent).substr(0, 4) + "%" });
            };

        addRow("Новый", newC);
        addRow("Собеседование", intC);
        addRow("Оффер", offC);
        addRow("Отказ", rejC);
        t.print(os);
    }

    os << "-----------------------------------------------------------------\n";
    os << "  ВСЕГО КАНДИДАТОВ В БАЗЕ: " << total << "\n";
    os << "=================================================================\n";
}

inline void printReportsMenu() {
    std::cout << "\n--- ОТЧЁТЫ ---\n"
        << "  1. Распределение по ролям\n"
        << "  2. Кандидаты по статусам\n"
        << "  3. Сохранить все отчёты в файл\n"
        << "  0. Назад\n"
        << "--------------\n";
}

inline void reportsMenu(Repository<Employee>& employees,
    Repository<Candidate>& candidates) {
    bool running = true;
    while (running) {
        printReportsMenu();
        int choice = readInt("Выбор: ", 0, 3);

        switch (choice) {
        case 1: reportByRoles(employees); break;
        case 2: reportCandidatesByStatus(candidates); break;
        case 3: {
            std::ofstream out("data_reports.txt");
            if (!out) {
                std::cout << "Ошибка: не удалось создать файл data_reports.txt\n";
            }
            else {
                // Передаем файловый поток в наши функции
                reportByRoles(employees, out);
                out << "\n\n"; // Два пробела между отчётами
                reportCandidatesByStatus(candidates, out);

                std::cout << "Все отчёты успешно сохранены в файл data_reports.txt!\n";
            }
            break;
        }
        case 0: running = false; break;
        }
    }
}