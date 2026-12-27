#pragma once
#include <string>
#include "Base.h"
using namespace std;

class Product : public Base {
	int amount;
	std::string productCompositionCalorieCount;
public:
	Product() : Base(), amount(0), productCompositionCalorieCount("") {}
	Product(int id, std::string name, std::string manufacturer, double price, std::string storagePeriod, int amount, std::string productCompositionCalorieCount)
		: Base(id, name, manufacturer, price, storagePeriod), amount(amount), productCompositionCalorieCount(productCompositionCalorieCount)
	{}
	~Product() override;
	Product(const Product& other)
		: Base(other), amount(other.amount), productCompositionCalorieCount(other.productCompositionCalorieCount)
	{}

	friend istream& operator>>(istream& in, Product& product);
	friend ostream& operator<<(ostream& out, Product& product);
	friend bool operator==(const Product& left, const Product& right);

	void showRecommendation() const override;
	void print(ostream& out) const override;

	int getAmount() const { return amount; }
	std::string getComposition() const { return productCompositionCalorieCount; }
};
