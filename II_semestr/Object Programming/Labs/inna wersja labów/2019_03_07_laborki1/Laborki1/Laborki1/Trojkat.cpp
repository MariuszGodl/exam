#include <iostream>
#include "Trojkat.h"
#include <math.h>

using namespace std;

Trojkat::Trojkat(double a, double b, double c) : a(a), b(b), c(c) //kostruktor
{
	cout << "Konstruktor Trojkata(" << a << "," << b << "," << c << ")" << endl;
}
double Trojkat::GetA() const {
	return a;
}
double Trojkat::GetB() const {
	return b;
}
double Trojkat::GetC() const {
	return c;
}
void Trojkat::SetA(double a) {
	this->a = a;
}
void Trojkat::SetB(double b) {
	this->b = b;
}
void Trojkat::SetC(double c) {
	this->c = c;
}
double Trojkat::Obwod() {
	return a + b + c;
}
double Trojkat::Pole() {
	double p, pole;
	p = (a + b + c) / 2; //wzor Herona
	pole = sqrt(p*(p - a)*(p - b)*(p - c));
	return pole;
}
void Trojkat::Wypisz(std::ostream& out) const {
	cout << "Nazwa figury: " << "Trojkat" << endl;
	cout << "Parametry figury: " << a << " x " << b << " x " << c << endl;
}
Trojkat::~Trojkat() {
	cout << "W tej chwili nastêpuje zniszczenie obiektu Trojkat o wymiarach " << a << " , " << b << " , " << c << endl;
}