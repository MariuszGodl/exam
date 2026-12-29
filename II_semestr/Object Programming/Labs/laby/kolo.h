#ifndef KOLO_H
#define KOLO_H

#include "zadanie.h"

using namespace std;

class Kolo : public FiguraPlaska {
	double r;
private:
	void Wypisz(ostream &out) const;
public:
	Kolo(double r);
	double GetR() const;
	void SetR(double r);

	double Obwod();
	double Pole();

	~Kolo();
};

#endif KOLO_H
