#include <iostream>
#include "Prostokat.h"

using namespace std;

Prostokat::Prostokat(double a, double b)
	: a(a), b(b)
{
	cout << "Kostruktor Prostokata(" << a << "," << b << ")" << endl;
}

double Prostokat::GetA() const {
	return a;
}

double Prostokat::GetB() const {
	return b;
}

void Prostokat::SetA(double a) {
	this->a = a;
}

void Prostokat::SetB(double b) {
	this->b = b;
}

double Prostokat::Obwod() {
	return a + a + b + b;
}

double Prostokat::Pole() {
	return a*b;
}

void Prostokat::Wypisz(ostream &out) const {
	out << "To jest prostokat. Jego obwod jest rowny " <<a+a+b+b<< ". Jego pole jest rowne " << a*b << ".";
	//cout << this->Obwod(); // ZAPYTAM SIÊ!
}

Prostokat::~Prostokat() {
	cout << "To jest destruktor Prostokata." << endl;
}