#ifndef TOJKAT_H
#define TROJKAT_H

#include "zadanie.h"

using namespace std;

class Trojkat : public FiguraPlaska {
private:
	double a, b, c;
protected:
	void Wypisz(ostream &out) const override;
public:
	Trojkat(double a, double b, double c);
	double GetA() const;
	void SetA(double a);
	double GetB() const;
	void SetB(double b);
	double GetC() const;
	void SetC(double c);
	void w();
	double Obwod() override;
	double Pole() override;

	~Trojkat() override;
};

#endif 