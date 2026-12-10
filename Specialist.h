#pragma once
#include"Employee.h"

namespace kyrsach {
    class Specialist : public Employee {
    public:
        using Employee::Employee; // Наследуем все конструкторы от Employee
        virtual ~Specialist() = default;
    };
}