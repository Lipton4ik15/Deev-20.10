#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <ctime>

using namespace std;

// Структура для хранения данных пользователя
struct User {
    int ID;
    string name;
    string surname;
    string email;
    string phone;
    string birth_date;
    string occupation; // занятие
};

// Глобальный список пользователей
vector<User> users;

// Вспомогательные массивы для генерации случайных данных
const string names[] = { "Иван", "Мария", "Алексей", "Анна", "Дмитрий", "Елена", "Сергей", "Ольга" };
const string surnames[] = { "Иванов", "Петрова", "Смирнов", "Сидорова", "Кузнецов", "Васильева", "Попов", "Воробьёва" };
const string domains[] = { "gmail.com", "yandex.ru", "mail.ru", "outlook.com" };

// Генератор случайных чисел
mt19937 gen(time(0));
uniform_int_distribution<> dis_name(0, 7);
uniform_int_distribution<> dis_phone(1000000000, 1900000000);
uniform_int_distribution<> dis_year(1950, 2005);
uniform_int_distribution<> dis_month(1, 12);
uniform_int_distribution<> dis_day(1, 28);

// 1. Генерировать список персонажей
void generateUsers(int count) {
    for (int i = 0; i < count; ++i) {
        User user;
        user.ID = users.empty() ? 1 : users.back().ID + 1;

        // Генерируем случайные имя и фамилию
        user.name = names[dis_name(gen)];
        user.surname = surnames[dis_name(gen)];

        // Формируем email
        user.email = user.name[0] + "." + user.surname + "@" + domains[dis_name(gen)];

        // Генерируем случайный номер телефона
        user.phone = "+7" + to_string(dis_phone(gen));

        // Генерируем случайную дату рождения
        user.birth_date = to_string(dis_year(gen)) + "-" +
            to_string(dis_month(gen)) + "-" +
            to_string(dis_day(gen));

        // По умолчанию — бездействует
        user.occupation = "бездействует";

        users.push_back(user);
    }
    cout << "Сгенерировано " << count << " пользователей." << endl;
}

// 2. Добавлять в список нового персонажа
void addUser(const string& name, const string& surname, const string& email,
    const string& phone, const string& birth_date, const string& occupation = "бездействует") {
    User user;
    user.ID = users.empty() ? 1 : users.back().ID + 1;
    user.name = name;
    user.surname = surname;
    user.email = email;
    user.phone = phone;
    user.birth_date = birth_date;
    user.occupation = occupation;

    users.push_back(user);
    cout << "Пользователь добавлен. ID: " << user.ID << endl;
}

// 3. Находить персонажа по ID (выводить информацию о нём)
void findUserById(int id) {
    for (const auto& user : users) {
        if (user.ID == id) {
            cout << "ID: " << user.ID << endl;
            cout << "Имя: " << user.name << endl;
            cout << "Фамилия: " << user.surname << endl;
            cout << "Email: " << user.email << endl;
            cout << "Телефон: " << user.phone << endl;
            cout << "Дата рождения: " << user.birth_date << endl;
            cout << "Занятие: " << user.occupation << endl;
            return;
        }
    }
    cout << "Пользователь с ID " << id << " не найден." << endl;
}

// 4. Назначать занятие
void assignOccupation(int id, const string& occupation) {
    for (auto& user : users) {
        if (user.ID == id) {
            user.occupation = occupation;
            cout << "Занятие для пользователя с ID " << id << " обновлено: " << occupation << endl;
            return;
        }
    }
    cout << "Пользователь с ID " << id << " не найден." << endl;
}

// Дополнительная функция: вывести всех пользователей (для отладки)
void printAllUsers() {
    if (users.empty()) {
        cout << "Список пользователей пуст." << endl;
        return;
    }

    for (const auto& user : users) {
        cout << "ID: " << user.ID
            << ", Имя: " << user.name
            << ", Фамилия: " << user.surname
            << ", Занятие: " << user.occupation << endl;
    }
}

// Пример использования библиотеки
int main() {
    // Генерируем 3 случайных пользователя
    generateUsers(3);

    // Добавляем конкретного пользователя
    addUser("Александр", "Пушкин", "pushkin@example.com",
        "+79991234567", "1799-06-06", "поэт");

    // Находим пользователя по ID
    findUserById(2);

    // Назначаем занятие
    assignOccupation(1, "программист");

    // Выводим всех пользователей
    printAllUsers();

    return 0;
}
