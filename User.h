#pragma once
#include<iostream>
#include<string>

#include "Employee.h" // Чтобы использовать константы ROLE_ADMIN и т.д.

namespace kyrsach {

    class User {
        int id = 0;
        std::string login;
        std::string password;
        int role = ROLE_EMPLOYEE; // По умолчанию
        int personId = -1;        // ID сотрудника из базы (-1 = нет привязки, например у админа)

    public:
        User() = default;
        User(int id, const std::string& login, const std::string& password, int role, int personId)
            : id(id), login(login), password(password), role(role), personId(personId) {
        }

        int getId() const { return id; }
        const std::string& getLogin() const { return login; }
        const std::string& getPassword() const { return password; }
        int getRole() const { return role; }
        int getPersonId() const { return personId; }

        void setLogin(const std::string& l) { login = l; }
        void setPassword(const std::string& p) { password = p; }
        void setRole(int r) { role = r; }
        void setPersonId(int pid) { personId = pid; }

        // Вспомогательный метод для красивого вывода
        std::string getRoleName() const {
            if (role == ROLE_ADMIN) return "Администратор";
            if (role == ROLE_HR) return "HR-специалист";
            if (role == ROLE_MANAGER) return "Менеджер";
            return "Сотрудник";
        }
    };

}