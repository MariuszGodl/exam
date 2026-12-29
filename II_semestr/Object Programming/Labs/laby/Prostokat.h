#ifndef PROSTOKAT_H
#define PROSTOKAT_H

#include "zadanie.h"

using namespace std;

class Prostokat : public FiguraPlaska {
private:
	double a, b;
protected:
	void Wypisz(ostream &out) const override;
public:
	Prostokat(double a, double b);
	double GetA() const;
	void SetA(double a);
	double GetB() const;
	void SetB(double b);

	double Obwod() override;
	double Pole() override;

	~Prostokat() override;
};

#endif PROSTOKAT_H