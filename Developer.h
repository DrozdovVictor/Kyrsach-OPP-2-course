#pragma once
#include<iostream>
#include<string>
#include<vector>

#include"Employee.h"

namespace kyrsach {

    class Developer : public Employee {
        int grade = GRADE_JUNIOR;

    public:
        Developer(int id, const std::string& fullName,
            const Date& birthDay, const ContactInfo& contacts,
            int personnelNumber, const Date& hireDate, int grade)
            : Employee(id, fullName, birthDay, contacts,
                personnelNumber, hireDate),
            grade(grade) {
            if (grade < GRADE_JUNIOR || grade > GRADE_LEAD)
                throw ValidationException("Неверный грейд: " + std::to_string(grade));
        }

        std::string getDuties() const override {
            return "Разработка и поддержка ПО";
        }
        std::string getRole() const override {
            return "Разработчик";
        }
        int getGrade() const {
            return grade;
        }
        void setGrade(int g) {
            if (g < GRADE_JUNIOR || g > GRADE_LEAD)
                throw ValidationException("Неверный грейд");
            grade = g;
        }

        void print(std::ostream& os) const override {
            os << "[Разработчик] " << getFullName();
        }
    };
}