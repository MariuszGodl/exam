#include <iostream>
#include "Kolo.h"
#include <math.h>
#define PI 3,141592653589 //czemu makro M_PI nie dziala?

using namespace std;

Kolo::Kolo(double r) : r(r) //kostruktor
{
	cout << "Konstruktor Kola" << endl;
}
double Kolo::GetR() const {
	return r;
}
void Kolo::SetR(double r) {
	this->r = r;
}
double Kolo::Obwod() {
	return 2 * PI * r;
}
double Kolo::Pole() {
	return PI*r*r;
}
void Kolo::Wypisz(std::ostream& out) const {
	cout << "Nazwa figury: " << "Pole" << endl;
	cout << "Promien figury: " << r << endl;
}
Kolo::~Kolo() {
	cout << "W tej chwili nastepuje zniszczenie obiektu Kolo o Promieniu " << r << endl;
}