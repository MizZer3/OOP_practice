#include <iostream>
#include "Product.h"
#include <string>
#include "Medicine.h"
#include "Vector.h"
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
using namespace std;
int menu();

int main()
{
    system("chcp 65001");
    int choice;

    vector<Base*>base1(4);
    for (int i = 0; i < base1.size(); i++) {
        choice = menu();
        switch (choice) {
        case(1):
            base1[i] = new Product();
            break;
        case(2):
            base1[i] = new Medicine();
            break;

        default:
            cout << "Невірний вибір, спробуйте ще раз.\n";
            i--;
            break;
        }
    }

    std::vector<Base*> base2 = base1;

    for (auto it = base1.begin(); it != base1.end(); ) {
        if (dynamic_cast<Product*>(*it) != nullptr) {
            it = base1.erase(it);
        }
        else {
            ++it;
        }
    }

    for (auto it = base2.begin(); it != base2.end(); ) {
        if (dynamic_cast<Medicine*>(*it) != nullptr) {
            it = base2.erase(it);
        }
        else {
            ++it;
        }
    }

    cout << "\nВектор 1 (тільки Medicine)\n";
    for (Base* item : base1) {
        cout << *item << endl;
    }

    cout << "\nВектор 2 (тільки Product)\n";
    for (Base* item : base2) {
        cout << *item << endl;
    }

    for (Base* item : base1) delete item;
    for (Base* item : base2) delete item;






    srand(time(0));

    vector<int> v1(10);
    for (size_t i = 0; i < v1.size(); i++) {
        v1[i] = 2 * (rand() % 50) + 1;
    }

    vector<int> v2(10);
    for (std::vector<int>::iterator it = v2.begin(); it != v2.end(); ++it) {
        *it = 2 * (rand() % 50 + 1);
    }

    vector<int> v3(v1.size() + v2.size());
    sort(v1.begin(), v1.end());
    sort(v2.begin(), v2.end());

    merge(v1.begin(), v1.end(), v2.begin(),
        v2.end(), v3.begin());

    for (int i = 0; i < v1.size(); i++) {
        cout << v1[i] << "\t";
    }
    cout << endl;
    for (int i = 0; i < v2.size(); i++) {
        cout << v2[i] << "\t";
    }
    cout << endl;
    for (int i = 0; i < v3.size(); i++) {
        cout << v3[i] << "\t";
    }
    cout << endl;
}



int menu() {
    int choice;
    cout << "Ввеідть 1 щоб створити продукт і 2 щоб створити ліки\n";
    cin >> choice;
    return choice;
}