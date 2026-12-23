#include <iostream>
#include "Product.h"
#include <string>
#include "Medicine.h"
#include "Vector.h"
using namespace std;
int menu();

int main()
{
    system("chcp 65001");

    Vector<int> vInt;
    for (int i = 1; i <= 12; i++) {
        vInt.push_back(i * 10);
    }
    vInt.pop_back();
    cout << "Vector<int> (size=" << vInt.getSize() << ", capacity=" << vInt.getCapacity() << "): ";
    for (int i = 0; i < vInt.getSize(); i++) {
        cout << vInt[i] << " ";
    }
    cout << endl;

    Vector<long> vLong;
    vLong.push_back(100000L);
    vLong.push_back(200000L);
    cout << "Vector<long>: " << vLong.at(0) << ", " << vLong.at(1) << endl;

    Vector<float> vFloat;
    vFloat.push_back(1.5f);
    vFloat.push_back(2.75f);
    cout << "Vector<float>: " << vFloat[0] << ", " << vFloat[1] << endl;

    Vector<double> vDouble;
    vDouble.push_back(3.14159);
    vDouble.push_back(2.71828);
    cout << "Vector<double>: " << vDouble[0] << ", " << vDouble[1] << endl;




    Vector<Base*> items;
    items.push_back(new Product(1, "Milk", "Galychyna", 45.5, "7 days", 2, "60 kcal"));
    items.push_back(new Product(2, "Bread", "Kyivhlib", 30.0, "3 days", 1, "250 kcal"));
    items.push_back(new Medicine(3, "Ibuprofen", "Darnitsa", 85.0, "2 years", false, "Ibuprofen 200mg"));
    items.push_back(new Medicine(4, "Amoxicillin", "Arterium", 160.0, "3 years", true, "Amoxicillin 500mg"));

    for (int i = 0; i < items.getSize(); i++) {
        items[i]->showRecommendation();
    }

    for (int i = 0; i < items.getSize(); i++) {
        delete items[i];
    }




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