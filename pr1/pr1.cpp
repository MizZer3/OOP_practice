#include <iostream>
#include "Product.h"
#include <string>
#include "Medicine.h"
using namespace std;
int main()
{
    system("chcp 65001");
    Medicine object;
    cin >> object;
    cout << object;
    Product object1, object2, object3;
    cin >> object1 >> object2 >> object3;
    cout << object1 << endl << object2 << endl << object3;
}

