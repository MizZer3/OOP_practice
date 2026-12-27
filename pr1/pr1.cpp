#include <iostream>
#include "Product.h"
#include <string>
#include "Medicine.h"
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <list>
#include <map>
using namespace std;

int menu();

int main()
{
    system("chcp 65001");
    int choice;

    srand(time(0));

    // --- п. 2–4: робота з std::list ---
    list<int> l1;
    for (int i = 0; i < 10; i++) {
        l1.push_back(2 * (rand() % 50) + 1);
    }

    list<int> l2(10);
    for (auto it = l2.begin(); it != l2.end(); ++it) {
        *it = 2 * (rand() % 50 + 1);
    }

    l1.sort();
    l2.sort();

    list<int> l3(l1.size() + l2.size());
    merge(l1.begin(), l1.end(), l2.begin(), l2.end(), l3.begin());

    cout << "l1: ";
    for (int x : l1) cout << x << "\t";
    cout << "\nl2: ";
    for (int x : l2) cout << x << "\t";
    cout << "\nl3: ";
    for (int x : l3) cout << x << "\t";
    cout << endl;

    map<int, Base*> objects;

    do {
        choice = menu();
        switch (choice) {
        case 1: {
            int typeChoice;
            cout << "Оберіть тип 1 - Продукт, 2 - Ліки: ";
            cin >> typeChoice;

            Base* obj = nullptr;
            if (typeChoice == 1) {
                obj = new Product();
            }
            else if (typeChoice == 2) {
                obj = new Medicine();
            }
            else {
                cout << "Невірний тип об'єкта.\n";
                break;
            }

            int id = obj->getId();
            if (objects.find(id) != objects.end()) {
                delete objects[id]; // звільняємо старий об'єкт, якщо такий ID вже існував
            }
            objects[id] = obj;
            cout << "Об'єкт з ID " << id << " додано до map.\n";
            break;
        }
        case 2: {
            int searchId;
            cout << "Введіть ID об'єкта для пошуку: ";
            cin >> searchId;

            auto it = objects.find(searchId);
            if (it != objects.end()) {
                cout << "\nЗнайдений об'єкт (ID = " << it->first << "):\n";
                cout << *(it->second) << endl;
            }
            else {
                cout << "Об'єкт з ID " << searchId << " не знайдено.\n";
            }
            break;
        }
        case 3: {
            if (objects.empty()) {
                cout << "Контейнер map порожній.\n";
            }
            else {
                cout << "\nУсі об'єкти в map:\n";
                for (const auto& pair : objects) {
                    cout << "--- ID: " << pair.first << " ---\n";
                    cout << *(pair.second) << endl;
                }
            }
            break;
        }
        case 0:
            cout << "Вихід з програми.\n";
            break;
        default:
            cout << "Невірний пункт меню, спробуйте ще раз.\n";
            break;
        }
    } while (choice != 0);

    for (auto& pair : objects) {
        delete pair.second;
    }

    return 0;
}

int menu() {
    int choice;
    cout << "\nMenu\n";
    cout << "1 - Додати об'єкт у map (Product або Medicine)\n";
    cout << "2 - Вивести об'єкт з map за ID\n";
    cout << "3 - Вивести всі об'єкти з map\n";
    cout << "0 - Вийти\n";
    cout << "Ваш вибір: ";
    cin >> choice;
    return choice;
}