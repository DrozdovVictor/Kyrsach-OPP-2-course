#pragma once
#include <vector>
#include <iostream>
#include <string>

#include <memory>

#include "Exceptions.h"

namespace kyrsach {

    // Шаблонный класс — обёртка над vector<unique_ptr<T>> с владением
    template<typename T>
    class Repository {
        std::vector<std::unique_ptr<T>> items;

    public:
        Repository() = default;
        ~Repository() = default;

        Repository(const Repository&) = delete;
        Repository& operator=(const Repository&) = delete;

        void add(T* item) {
            if (item == nullptr)
                throw ValidationException("Нельзя добавить пустой указатель в репозиторий");
            items.push_back(std::unique_ptr<T>(item));
        }

        // findById — есть у T метод getId() (Person и наследники).
        // Для типов без getId метод не инстанцируется, пока его не вызовут.
        T* findById(int id) const {
            for (const auto& item : items) {
                if (item->getId() == id) return item.get();
            }
            throw NotFoundException("Объект с id=" + std::to_string(id) + " не найден");
        }

        // Проверяет, существует ли объект с таким ID
        bool containsId(int id) const {
            for (const auto& item : items) { // <--- Итерируемся по unique_ptr
                if (item->getId() == id) return true;
            }
            return false;
        }

        // Возвращает минимальный свободный ID (начиная с 1)
        int getNextAvailableId() const {
            int id = 1;
            while (containsId(id)) {
                ++id;
            }
            return id;
        }

        // Шаблонный метод: поиск по предикату
        template<typename Predicate>
        T* findFirst(Predicate pred) const {
            for (const auto& item : items) {
                if (pred(item.get())) return item.get();
            }
            throw NotFoundException("Объект не найден по заданному критерию");
        }

        // Шаблонный метод: найти всех по предикату
        template<typename Predicate>
        std::vector<T*> findAll(Predicate pred) const {
            std::vector<T*> result;
            for (const auto& item : items) {
                if (pred(item.get())) result.push_back(item.get());
            }
            return result;
        }

        void removeById(int id) {
            for (auto it = items.begin(); it != items.end(); ++it) {
                if ((*it)->getId() == id) {
                    items.erase(it);
                    return;
                }
            }
            throw NotFoundException("Объект с id=" + std::to_string(id) + " не найден");
        }

        // Метод удаления по индексу
        void removeAt(int index) {
            if (index >= 0 && index < static_cast<int>(items.size())) {
                //delete items[index];
                items.erase(items.begin() + index);
            }
        }

        std::vector<T*> getAll() const {
            std::vector<T*> result;
            result.reserve(items.size());
            for (const auto& item : items) {
                result.push_back(item.get());
            }
            return result;
        }

        int  size()  const { return static_cast<int>(items.size()); }
        bool empty() const { return items.empty(); }

        void clear() {
            items.clear();
        }
    };
}
