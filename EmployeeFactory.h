#pragma once
#include <string>

#include"Classes.h"

namespace kyrsach {

    // Паттерн «Фабричный метод» (Factory Method).
    // Только статические методы — экземпляр создать нельзя.
    class EmployeeFactory {
        inline static int nextPersonnelNumber = 101;

    public:
        EmployeeFactory() = delete;
        friend class Storage; // ← доступ к nextPersonnelNumber

        static Developer* createDeveloper(
            int id,
            const std::string& fullName,
            const Date& birthDay,
            const ContactInfo& contacts,
            const Date& hireDate,
            int grade)
        {
            return new Developer(
                id,
                fullName, birthDay, contacts,
                nextPersonnelNumber++,
                hireDate, grade);
        }

        static Manager* createManager(
            int id,
            const std::string& fullName,
            const Date& birthDay,
            const ContactInfo& contacts,
            const Date& hireDate,
            int grade)
        {
            return new Manager(
                id,
                fullName, birthDay, contacts,
                nextPersonnelNumber++,
                hireDate, grade);
        }

        static HRSpecialist* createHR(
            int id,
            const std::string& fullName,
            const Date& birthDay,
            const ContactInfo& contacts,
            const Date& hireDate, 
            int grade)
        {
            return new HRSpecialist(
                id,
                fullName, birthDay, contacts,
                nextPersonnelNumber++,
                hireDate, grade);
        }

        static Candidate* createCandidate(
            int id,
            const std::string& fullName,
            const Date& birthDay,
            const ContactInfo& contacts)
        {
            return new Candidate(
                id,
                fullName, birthDay, contacts);
        }
    };
}