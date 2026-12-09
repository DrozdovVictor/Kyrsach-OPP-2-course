#pragma once
#include <iostream>
#include <string>
#include <vector>

#include <algorithm>  // Для сортировки

inline std::string gradeToStr(int g);

namespace kyrsach {

    // Вспомогательная функция: считает количество символов в UTF-8,
    // а не байт (кириллица занимает 2 байта, но 1 знакоместо).
    inline size_t utf8_length(const std::string& str) {
        size_t len = 0;
        for (char c : str) {
            if (c == '\r') continue; // Игнорируем возврат каретки Windows
            // Пропускаем байты-продолжения (10xxxxxx)
            if ((c & 0xC0) != 0x80) ++len;
        }
        return len;
    }

    class Table {
        std::vector<std::string> headers;
        std::vector<std::vector<std::string>> rows;
    public:
        Table(std::vector<std::string> h) : headers(h) {}

        void addRow(const std::vector<std::string>& r) {
            rows.push_back(r);
        }

        void print(std::ostream& os = std::cout) const {
            if (headers.empty()) return;
            std::vector<size_t> widths(headers.size(), 0);

            for (size_t i = 0; i < headers.size(); ++i) {
                widths[i] = utf8_length(headers[i]);
            }
            for (const auto& row : rows) {
                for (size_t i = 0; i < row.size() && i < widths.size(); ++i) {
                    size_t len = utf8_length(row[i]);
                    if (len > widths[i]) widths[i] = len;
                }
            }

            auto print_sep = [&]() {
                os << "+";
                for (size_t w : widths) os << std::string(w + 2, '-') << "+";
                os << "\n";
                };

            print_sep();
            // Заголовки
            os << "|";
            for (size_t i = 0; i < headers.size(); ++i) {
                os << " " << headers[i] << std::string(widths[i] - utf8_length(headers[i]), ' ') << " |";
            }
            os << "\n";
            print_sep();

            // Данные
            for (const auto& row : rows) {
                os << "|";
                for (size_t i = 0; i < headers.size(); ++i) {
                    std::string val = (i < row.size()) ? row[i] : "";
                    os << " " << val << std::string(widths[i] - utf8_length(val), ' ') << " |";
                }
                os << "\n";
            }
            print_sep();
            //std::cout << rows.size() << " строк(и) в наборе\n";
        }
    };

    inline void printEmployeesTable(Repository<Employee>& employees) {
        if (employees.empty()) {
            std::cout << "  (пусто)\n";
            return;
        }

        // Получаем список и сортируем его по ID
        std::vector<Employee*> list = employees.getAll();
        std::sort(list.begin(), list.end(), [](Employee* a, Employee* b) {
            return a->getId() < b->getId();
            });

        Table t({ "ID", "ФИО", "Роль", "Грейд", "Должность", "Грейд дол.", "Статус" });
        for (Employee* e : list) {
            std::string statusStr = (e->getStatus() == STATUS_ACTIVE) ? "Работает" :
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
                statusStr
                });
        }
        t.print();
    }
    inline void printCandidatesTable(Repository<Candidate>& candidates) {
        if (candidates.empty()) {
            std::cout << "  (пусто)\n";
            return;
        }

        // Получаем список и сортируем его по ID
        std::vector<Candidate*> list = candidates.getAll();
        std::sort(list.begin(), list.end(), [](Candidate* a, Candidate* b) {
            return a->getId() < b->getId();
            });


        Table t({ "ID", "ФИО", "Статус", "Желаемая должность" });
        for (Candidate* c : list) {
            std::string statusStr = (c->getStatus() == CAND_NEW) ? "Новый" :
                (c->getStatus() == CAND_INTERVIEW) ? "Собеседование" :
                (c->getStatus() == CAND_OFFERED) ? "Оффер" : "Отказ";

            Position* p = c->getDesiredPosition();
            std::string pos = p ? p->getTitle() : "-";
            std::string reqGrade = p ? gradeToStr(p->getGrade()) : "-"; // <--- Грейд должности

            t.addRow({
                std::to_string(c->getId()),
                c->getFullName(),
                statusStr,
                pos,
                reqGrade
                });
        }
        t.print();
    }
    inline void printPositionsTable(Repository<Position>& positions) {
        if (positions.empty()) {
            std::cout << "  (пусто)\n";
            return;
        }
        Table t({ "Название", "Грейд" });
        for (Position* p : positions.getAll()) {
            std::string gradeStr = (p->getGrade() == GRADE_JUNIOR) ? "Junior" :
                (p->getGrade() == GRADE_MIDDLE) ? "Middle" :
                (p->getGrade() == GRADE_SENIOR) ? "Senior" : "Lead";
            t.addRow({ p->getTitle(), gradeStr });
        }
        t.print();
    }
}
