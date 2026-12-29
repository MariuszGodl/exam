#pragma once
#include "FiguraPlaska.h"

class Kolo : public FiguraPlaska {
	double r; //promieñ kola, 
protected:
	void Wypisz(std::ostream& out) const override;
public:
	Kolo(double r); //kostruktor
	double GetR() const;
	void SetR(double r);
	double Obwod() override;
	double Pole() override;

	~Kolo() override;
};

