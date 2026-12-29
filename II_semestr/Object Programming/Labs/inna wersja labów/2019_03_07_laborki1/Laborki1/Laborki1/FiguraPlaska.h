#pragma once
#include <iostream>

class FiguraPlaska 
{
public://protected:
	virtual void Wypisz(std::ostream& out) const = 0; //metoda czysto wirtualna, bêdzie mog³a byæ nadpisywana w klasach potomnych
	friend std::ostream& operator<<(std::ostream& os, const FiguraPlaska& figura);
public:
	virtual double Pole() = 0;
	virtual double Obwod() = 0;
	virtual ~FiguraPlaska(); //destruktor
};

