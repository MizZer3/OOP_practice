#pragma once
#include <string>
#include <iostream>
using namespace std;

class Base {
protected:
	int id;
	string name;
	string manufacturer;
	double price;
	string storagePeriod;
public:
	Base() : id(0), price(0.0) {}
	Base(int id, string name, string manufacturer, double price, string storagePeriod)
		: id(id), name(name), manufacturer(manufacturer), price(price), storagePeriod(storagePeriod)
	{}
	virtual ~Base() = default;
	Base(const Base& other) = default;

	friend istream& operator>>(istream& in, Base& base);
	friend ostream& operator<<(ostream& out, const Base& base);
	friend bool operator==(const Base& left, const Base& right);

	virtual void showRecommendation() const = 0;
	virtual void print(ostream& out) const;
	std::string toString() const;

	int getId() const { return id; }
	string getName() const { return name; }
	string getManufacturer() const { return manufacturer; }
	double getPrice() const { return price; }
	string getStoragePeriod() const { return storagePeriod; }
};
