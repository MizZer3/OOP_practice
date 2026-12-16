#pragma once
#include <string>
using namespace std;

class Medicine {
	int id;
	string name;
	string manufacturer;
	double price;
	string storagePeriod;
	bool prescriptionNeed;
	string activeIngredients;
public:
	Medicine() {};
	Medicine(int id, string name, string manufacturer, double price, string storagePeriod, bool prescriptionNeed, string activeIngredients)
		:id(id), name(name), manufacturer(manufacturer), price(price), storagePeriod(storagePeriod), prescriptionNeed(prescriptionNeed), activeIngredients(activeIngredients)
	{};
	~Medicine() {};
	Medicine(const Medicine& other)
		:id(other.id), name(other.name), manufacturer(other.manufacturer), price(other.price), storagePeriod(other.storagePeriod), prescriptionNeed(other.prescriptionNeed), activeIngredients(other.activeIngredients)
	{
	};

	friend istream& operator >> (istream& in, Medicine& Medicine);
	friend ostream& operator << (ostream& out, Medicine& Medicine);
	friend bool operator == (const Medicine& left, const Medicine& right);
};