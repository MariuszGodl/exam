#define _USE_MATH_DEFINES
#include "kolo.h"
#include <iostream>
#include <cmath>

using namespace std;

Kolo::Kolo(double r)
	:r(r)
{
	cout << "To jest konstruktor kola o promieniu " << r << "." << endl;
}

double Kolo::GetR() const {
	return r;
}

void Kolo::SetR(double r) {
	this->r = r;
}

double Kolo::Obwod() {
	return 2 * M_PI*r;
}

double Kolo::Pole() {
	return M_PI * r * r;
}

void Kolo::Wypisz(ostream &out) const {
	out << "To jest kolo. To jest jego obwod " << 2 * M_PI *r << ". To jest jego pole " << M_PI * r * r << endl;
}

Kolo::~Kolo() {
	cout << "To jest destruktor kola.";
}