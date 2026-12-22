#include <iostream>
#include "Product.h"
#include <string>
#include "Medicine.h"
using namespace std;
int menu();

int main()
{
    system("chcp 65001");
    const int size = 5;
    int choice;
    Base* arr[size];
    for (int i = 0; i < size; i++) {
        choice = menu();
        switch (choice) {
        case(1):
            arr[i] = new Product();
            break;
        case(2):
            arr[i] = new Medicine();
            break;
        }
    }

    for (int i = 0; i < size; i++) {
        cout << *arr[i] << endl;
    }

    for (int i = 0; i < size; i++) {
        arr[i]->showRecommendation();
    }

    for (int i = 0; i < size; i++) {
        delete arr[i];
    }
}

int menu() {
    int choice;
    cout << "Ввеідть 1 щоб створити продукт і 2 щоб створити ліки\n";
    cin >> choice;
    return choice;
}