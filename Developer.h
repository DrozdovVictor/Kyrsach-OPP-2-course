#pragma once
#include<iostream>
#include<string>
#include<vector>

#include"Employee.h"

namespace kyrsach {

    class Developer : public Employee {
    public:
        Developer(int id, const std::string& fullName,
            const Date& birthDay, const ContactInfo& contacts,
            int personnelNumber, const Date& hireDate, int grade)
            : Employee(id, fullName, birthDay, contacts,
                personnelNumber, hireDate, grade) {}

        std::string getDuties() const override {
            return "Разработка и поддержка ПО";
        }
        std::string getRole() const override {
            return "Разработчик";
        }
        
        void print(std::ostream& os) const override {
            os << "[Разработчик] " << getFullName();
        }
    };
}