#pragma once
#include "FiguraPlaska.h"

class Prostokat : public FiguraPlaska {
private:
	double a, b; //boki prostokata
public://protected:
	void Wypisz(std::ostream& out) const override; //odpowiednik metody czysto wirtualnej Wypisz z klasy FiguraPlaska
public:
	Prostokat(double a, double b); //konstruktor, przyjmuje dwa parametry typu double - dlugosci bokow
	double GetA() const; //getery, setery - odczytuj¹ i zapisuj¹ w³aœciwoœci obiektu
	void SetA(double a);
	double GetB() const;
	void SetB(double b);
	double Obwod() override; //nadpisanie metod Obwod, Pole oraz destruktora
	double Pole() override;

	~Prostokat() override;
};

