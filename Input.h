#pragma once
#include <iostream>
#include <string>

#include <cstdlib> // для system()

#include "Person.h"

namespace kyrsach {

    const int DEFAULT_INT_MIN = 0;
    const int DEFAULT_INT_MAX = 100;

    inline void clearInput() {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
    }

    inline void clearConsole() {
        system("cls"); // Очистка консоли для Windows
    }

    inline int readInt(const std::string& prompt,
        int min = DEFAULT_INT_MIN, int max = DEFAULT_INT_MAX) {
        while (true) {
            std::cout << prompt;
            int x;
            std::cin >> x;
            if (std::cin.fail()) {
                clearInput();
                std::cout << "Ошибка: введите целое число.\n";
                continue;
            }
            clearInput();
            if (x < min || x > max) {
                std::cout << "Ошибка: число должно быть в [" << min << ", " << max << "].\n";
                continue;
            }
            return x;
        }
    }

    inline double readDouble(const std::string& prompt, double min = 0.0) {
        while (true) {
            std::cout << prompt;
            double x;
            std::cin >> x;
            if (std::cin.fail()) {
                clearInput();
                std::cout << "Ошибка: введите число.\n";
                continue;
            }
            clearInput();
            if (x < min) {
                std::cout << "Ошибка: число должно быть >= " << min << ".\n";
                continue;
            }
            return x;
        }
    }

    inline std::string readLine(const std::string& prompt) {
        while (true) {
            std::cout << prompt;
            std::string s;
            std::getline(std::cin, s);
            if (s.find('|') != std::string::npos) {
                std::cout << "Ошибка: символ '|' запрещён (используется как разделитель файла).\n";
                continue;
            }
            return s;
        }
    }

    inline Date readDate(const std::string& prompt) {
        while (true) {
            std::cout << prompt << " (дд мм гггг): ";
            Date d;
            std::cin >> d;                 // ← здесь используется operator>>
            if (std::cin.fail()) {
                clearInput();
                std::cout << "Ошибка: введите три целых числа.\n";
                continue;
            }
            clearInput();
            if (d.day < 1 || d.day > 31 ||
                d.month < 1 || d.month > 12 ||
                d.year < 1900) {
                std::cout << "Ошибка: некорректная дата.\n";
                continue;
            }
            return d;
        }
    }

    // Проверка телефона (формат РБ: начинается на +375 и длина около 13-14 символов)
    inline bool isValidPhone(const std::string& phone) {
        return phone.length() >= 13 && phone.substr(0, 4) == "+375";
    }
    // Проверка почты (наличие @ и точки)
    inline bool isValidEmail(const std::string& email) {
        return email.find('@') != std::string::npos && email.find('.') != std::string::npos;
    }

    inline ContactInfo readContactInfo(const std::string& prompt) {
        std::cout << "--- " << prompt << " ---\n";
        ContactInfo c;

        while (true) {
            c.phone = readLine("Телефон (формат +375XXXXXXXXX): ");
            if (isValidPhone(c.phone)) {
                break;
            }
            std::cout << "Ошибка: неверный формат телефона. Пример: +375291234567\n";
        }

        while (true) {
            c.email = readLine("Email (например: name@mail.ru): ");
            if (isValidEmail(c.email)) {
                break;
            }
            std::cout << "Ошибка: email должен содержать символы '@' и '.'\n";
        }

        return c;
    }
    inline void editContacts(Person* p) {
        ContactInfo c = p->getContacts(); // Берем текущие контакты

        std::cout << "\nТекущий телефон: " << c.phone << "\n";
        std::cout << "Текущий Email:   " << c.email << "\n";
        std::cout << "(Нажмите Enter, чтобы оставить текущее значение)\n";

        // Редактирование телефона
        while (true) {
            std::string newPhone = readLine("Новый телефон: ");
            if (newPhone.empty()) {
                break; // Оставляем старый
            }
            if (isValidPhone(newPhone)) {
                c.phone = newPhone;
                break; // Новый валидный
            }
            std::cout << "Ошибка: неверный формат. Пример: +375291234567\n";
        }

        // Редактирование почты
        while (true) {
            std::string newEmail = readLine("Новый Email: ");
            if (newEmail.empty()) {
                break; // Оставляем старый
            }
            if (isValidEmail(newEmail)) {
                c.email = newEmail;
                break; // Новый валидный
            }
            std::cout << "Ошибка: email должен содержать '@' и '.'\n";
        }

        p->setContacts(c); // Сохраняем изменения
        std::cout << "Контакты сохранены.\n";
    }

    // Проверка, что кандидат не младше 15 лет
    inline bool isAtLeast15Years(const Date& birth, const Date& hire) {
        int age = hire.year - birth.year;
        if (hire.month < birth.month || (hire.month == birth.month && hire.day < birth.day)) {
            age--; // День рождения в этом году ещё не наступил
        }
        return age >= 15;
    }

    // Ввод даты найма с привязкой к дате рождения
    inline Date readHireDate(const std::string& prompt, const Date& birthDate) {
        while (true) {
            Date hire = readDate(prompt);
            if (!isAtLeast15Years(birthDate, hire)) {
                std::cout << "Ошибка: сотрудник должен быть старше 15 лет на момент найма.\n";
            }
            else {
                return hire;
            }
        }
    }

    // Вспомогательная функция для перевода строки в нижний регистр (UTF-8), т.к. стандартный std::tolower 
    // не умеет работать с русскими буквами в UTF-8.
    inline std::string toLower(std::string s) {
        for (size_t i = 0; i < s.length(); ++i) {
            unsigned char c = s[i];
            if (c >= 'A' && c <= 'Z') {
                s[i] = c + 32; // Латиница A-Z
            }
            else if (c == 0xD0) { // Первый байт кириллицы
                if (i + 1 < s.length()) {
                    unsigned char c2 = s[i + 1];
                    if (c2 >= 0x90 && c2 <= 0x9F) { // А-П
                        s[i + 1] = c2 + 0x20;
                    }
                    else if (c2 >= 0xA0 && c2 <= 0xAF) { // Р-Я
                        s[i] = 0xD1;        // Меняем первый байт
                        s[i + 1] = c2 - 0x20;
                    }
                }
            }
            else if (c == 0xD1) { // Первый байт для Ё и строчных р-я
                if (i + 1 < s.length()) {
                    unsigned char c2 = s[i + 1];
                    if (c2 == 0x81) { // Ё
                        s[i + 1] = 0x91; // ё
                    }
                }
            }
        }
        return s;
    }

    inline std::string formatDate(const Date& d) {
        std::string day = (d.day < 10 ? "0" : "") + std::to_string(d.day);
        std::string mon = (d.month < 10 ? "0" : "") + std::to_string(d.month);
        return day + "." + mon + "." + std::to_string(d.year);
    }
}