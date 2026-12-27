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
	out << "ID: " << id << "\n";
	out << "Назва: " << name << "\n";
	out << "Виробник: " << manufacturer << "\n";
	out << "Ціна: " << price << "\n";
	out << "Термін зберігання: " << storagePeriod << "\n";
}

ostream& operator<<(ostream& out, const Base& base) {
	base.print(out);
	return out;
}
