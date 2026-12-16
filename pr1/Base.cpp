#include "Base.h"
#include <iostream>
using namespace std;

istream& operator>>(istream& in, Base& base) {
	cout << "Введіть id: ";
	in >> base.id;
	cout << "Введіть назву: ";
	in >> base.name;
	cout << "Введіть виробника: ";
	in >> base.manufacturer;
	cout << "Введіть ціну: ";
	in >> base.price;
	cout << "Введіть термін зберігання: ";
	in >> base.storagePeriod;
	return in;
}

ostream& operator<<(ostream& out, const Base& base) {
	out << "id: " << base.id << endl;
	out << "назву: " << base.name << endl;
	out << "виробника: " << base.manufacturer << endl;
	out << "ціну: " << base.price << endl;
	out << "термін зберігання: " << base.storagePeriod << endl;
	return out;
}

bool operator==(const Base& left, const Base& right) {
	return left.id == right.id
		&& left.name == right.name
		&& left.manufacturer == right.manufacturer
		&& left.price == right.price
		&& left.storagePeriod == right.storagePeriod;
}