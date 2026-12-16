#include "Product.h"
#include <iostream>
using namespace std;

Product::~Product() = default;

istream& operator >> (istream& in, Product &product) {
	cout << "Введіть id: ";
	in >> product.id;
	cout << "Ввеідть назву продукту: ";
	in >> product.name;
	cout << "Ввеідть виробника: ";
	in >> product.manufacturer;
	cout << "Введіть ціну: ";
	in >> product.price;
	cout << "Введіть термін зберігання: ";
	in >> product.storagePeriod;
	cout << "Введіть кількість: ";
	in >> product.amount;
	cout << "Введіть склад продукту кількість калорій (на 100 г): ";
	in >> product.productCompositionCalorieCount;
	return in;
}

ostream& operator << (ostream& out, Product& product) {
	cout << "id: " << product.id << endl;
	cout << "назву продукту: " << product.name << endl;
	cout << "виробника: " << product.manufacturer << endl;
	cout << "ціну: " << product.price << endl;
	cout << "термін зберігання: " << product.storagePeriod << endl;
	cout << "кількість: " << product.amount << endl;
	cout << "склад продукту кількість калорій (на 100 г): " << product.productCompositionCalorieCount << endl;
	return out;
}

bool operator == (const Product& left, const Product& right) {
	if (left.id == right.id
		&& left.name == right.name
		&& left.manufacturer == right.manufacturer
		&& left.price == right.price
		&& left.storagePeriod == right.storagePeriod
		&& left.amount == right.amount
		&& left.productCompositionCalorieCount == right.productCompositionCalorieCount)
		return true;
	return false;
}