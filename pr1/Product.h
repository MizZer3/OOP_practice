#pragma once
#include <string>
using namespace std;

class Product {
	int id;
	std::string name;
	std::string manufacturer;
	double price;
	std::string storagePeriod;
	int amount;
	std::string productCompositionCalorieCount;
public:
	Product() {};
	Product(int id, std::string name, std::string manufacturer, double price, std::string storagePeriod, int amount, std::string productCompositionCalorieCount)
		:id(id), name(name), manufacturer(manufacturer), price(price), storagePeriod(storagePeriod), amount(amount), productCompositionCalorieCount(productCompositionCalorieCount)
	{};
	~Product();
	Product(const Product& other)
		:id(other.id), name(other.name), manufacturer(other.manufacturer), price(other.price), storagePeriod(other.storagePeriod), amount(other.amount), productCompositionCalorieCount(other.productCompositionCalorieCount)
	{};

	friend istream& operator >> (istream& in, Product& product);
	friend ostream& operator << (ostream& out, Product& product);
	friend bool operator == (const Product& left, const Product& right);
};
