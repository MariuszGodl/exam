#include "trojkat.h"
#include <iostream>
#include <math.h>

using namespace std;

Trojkat::Trojkat(double a, double b, double c)
	: a(a), b(b), c(c)
{
	cout << "Konstruktor trojkata o bokach " << a << "," << b << "," << c << ";" << endl;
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
	double p,q,r;
	p = (1/2) * (a + b + c);
	q = p * (p - a)*(p - b)*(p - c);
	r = sqrt(q);
	return r;
}

void Trojkat::Wypisz(ostream &out) const {
	out << "To jest trojkat. Jego obwod " << a + b + c << ". To jest jego pole " << endl;
}

Trojkat::~Trojkat() {
	cout << "To jest destruktor trojkata." << endl;
}