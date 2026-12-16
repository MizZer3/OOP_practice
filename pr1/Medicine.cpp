#include "Medicine.h"
#include <iostream>
using namespace std;

istream& operator >> (istream& in, Medicine& Medicine) {
	cout << "Введіть id: ";
	in >> Medicine.id;
	cout << "Ввеідть назву продукту: ";
	in >> Medicine.name;
	cout << "Ввеідть виробника: ";
	in >> Medicine.manufacturer;
	cout << "Введіть ціну: ";
	in >> Medicine.price;
	cout << "Введіть термін зберігання: ";
	in >> Medicine.storagePeriod;
	cout << "Введіть чи потрібен рецепт: ";
	in >> Medicine.prescriptionNeed;
	cout << "Введіть активні інгредієнти: ";
	in >> Medicine.activeIngredients;
	return in;
}

ostream& operator << (ostream& out, Medicine& Medicine) {
	cout << "id: " << Medicine.id << endl;
	cout << "назву продукту: " << Medicine.name << endl;
	cout << "виробника: " << Medicine.manufacturer << endl;
	cout << "ціну: " << Medicine.price << endl;
	cout << "термін зберігання: " << Medicine.storagePeriod << endl;
	cout << "чи потрібен рецепт: " << Medicine.prescriptionNeed << endl;
	cout << "активні інгредієнти: " << Medicine.activeIngredients << endl;
	return out;
}

bool operator == (const Medicine& left, const Medicine& right) {
	if (left.id == right.id
		&& left.name == right.name
		&& left.manufacturer == right.manufacturer
		&& left.price == right.price
		&& left.storagePeriod == right.storagePeriod
		&& left.prescriptionNeed == right.prescriptionNeed
		&& left.activeIngredients == right.activeIngredients)
		return true;
	return false;
}