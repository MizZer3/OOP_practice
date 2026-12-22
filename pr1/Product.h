#pragma once
#include <string>
#include "Base.h"
using namespace std;

class Product : public Base{
	int amount;
	std::string productCompositionCalorieCount;
public:
	Product() { cin >> *this; };
	Product(int id, std::string name, std::string manufacturer, double price, std::string storagePeriod, int amount, std::string productCompositionCalorieCount)
		:Base(id, name, manufacturer, price, storagePeriod), amount(amount), productCompositionCalorieCount(productCompositionCalorieCount)
	{};
	~Product();
	Product(const Product& other)
		:Base(id, name, manufacturer, price, storagePeriod), amount(other.amount), productCompositionCalorieCount(other.productCompositionCalorieCount)
	{};

	friend istream& operator >> (istream& in, Product& product);
	friend ostream& operator << (ostream& out, Product& product);
	friend bool operator == (const Product& left, const Product& right);

	virtual void showRecommendation() const override;

	void print(ostream& out) const override;
};
