#include "Medicine.h"
#include <iostream>
using namespace std;

istream& operator >> (istream& in, Medicine& med) {
	in >> static_cast<Base&>(med);
	cout << "Введіть чи потрібен рецепт: ";
	in >> med.prescriptionNeed;
	cout << "Введіть активні інгредієнти: ";
	in >> med.activeIngredients;
	return in;
}

ostream& operator<<(ostream& out, const Medicine& med) {
	med.print(out);
	return out;
}

bool operator == (const Medicine& left, const Medicine& right) {
	return static_cast<const Base&>(left) == static_cast<const Base&>(right)
		&& left.prescriptionNeed == right.prescriptionNeed
		&& left.activeIngredients == right.activeIngredients;
}

void Medicine::showRecommendation() const {
	cout << "Ліки \"" << name << "\": ";
	if (prescriptionNeed) {
		cout << "потрібен рецепт лікаря. ";
	}
	else {
		cout << "не потрібен рецепт лікаря";
	}
	cout << "Активні інгредієнти: " << activeIngredients << endl;
}

void Medicine::print(ostream& out) const {
	Base::print(out);
	out << "чи потрібен рецепт: " << prescriptionNeed << endl;
	out << "активні інгредієнти: " << activeIngredients << endl;
}