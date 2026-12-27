#include "Product.h"
#include <iostream>
#include <sstream>
using namespace std;

Product::~Product() = default;

istream& operator>>(istream& in, Product& product) {
	in >> static_cast<Base&>(product);
	cout << "Введіть кількість: ";
	in >> product.amount;
	cout << "Введіть склад продукту та кількість калорій (на 100 г): ";
	in >> product.productCompositionCalorieCount;
	return in;
}

ostream& operator<<(ostream& out, Product& product) {
	product.print(out);
	return out;
}

bool operator==(const Product& left, const Product& right) {
	return static_cast<const Base&>(left) == static_cast<const Base&>(right)
		&& left.amount == right.amount
		&& left.productCompositionCalorieCount == right.productCompositionCalorieCount;
}

void Product::showRecommendation() const {
	cout << "Продукт \"" << name << "\": ";
	if (amount > 0) {
		cout << "у наявності (" << amount << " шт.), загальна вартість: " << price * amount << ". ";
	}
	else {
		cout << "немає в наявності. ";
	}
	cout << "Склад/калорійність: " << productCompositionCalorieCount << endl;
}

void Product::print(ostream& out) const {
	Base::print(out);
	out << "Кількість: " << amount << "\n";
	out << "Склад та калорійність (на 100 г): " << productCompositionCalorieCount << "\n";
}

std::string Product::toString() const {
	std::ostringstream oss;
	print(oss);
	return oss.str();
}
