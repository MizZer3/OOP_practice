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

bool operator==(const Base& left, const Base& right) {
	return left.id == right.id
		&& left.name == right.name
		&& left.manufacturer == right.manufacturer
		&& left.price == right.price
		&& left.storagePeriod == right.storagePeriod;
}

void Base::print(ostream& out) const {
	out << "id: " << id << endl;
	out << "назва: " << name << endl;
	out << "виробник: " << manufacturer << endl;
	out << "ціна: " << price << endl;
	out << "термін зберігання: " << storagePeriod << endl;
}

ostream& operator<<(ostream& out, const Base& base) {
	base.print(out);
	return out;
}