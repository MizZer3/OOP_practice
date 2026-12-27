#pragma once
#include <string>
#include "Base.h"
using namespace std;

class Medicine : public Base {
	bool prescriptionNeed;
	string activeIngredients;
public:
	Medicine() : Base(), prescriptionNeed(false), activeIngredients("") {}
	Medicine(int id, string name, string manufacturer, double price, string storagePeriod, bool prescriptionNeed, string activeIngredients)
		: Base(id, name, manufacturer, price, storagePeriod), prescriptionNeed(prescriptionNeed), activeIngredients(activeIngredients)
	{}
	~Medicine() override = default;
	Medicine(const Medicine& other) = default;

	friend istream& operator>>(istream& in, Medicine& med);
	friend ostream& operator<<(ostream& out, const Medicine& med);
	friend bool operator==(const Medicine& left, const Medicine& right);

	void showRecommendation() const override;
	void print(ostream& out) const override;

	bool getPrescriptionNeed() const { return prescriptionNeed; }
	string getActiveIngredients() const { return activeIngredients; }
};
