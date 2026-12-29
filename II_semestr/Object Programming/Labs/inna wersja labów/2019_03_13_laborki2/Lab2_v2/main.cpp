#include <iostream>
#include "Library.h"

using namespace std;

int main(int argc, char **argv)
{
	// kod testuj?cy z pliku PDF
	Library e;
	cout << "e: " << e << endl;
	//3-5 ksi?¿ek
	Library l1 =
	{
		{"Remigiusz Mroz", "Umorzenie"},
		{"Gutowski Cezary", "Niezniszczalny"},
		{"Weronika Krol", "ABC"} ,
		{"Michaelides Alex","Pacjentka"},
		{"Lackberg Camilia", "Zlota klatka"}
	};
	cout << "l1: " << l1 << endl;
	Library l2(2);
	cout << "l2: " << l2 << endl;
	l2[0] = { "Pilipiuk Andrzej", "Zly las" };
	l2[1] = { "Lipinska Blanka", "Ten dzien" };
	cout << "l2: " << l2 << endl;
	e = std::move(l2);
	cout << "e: " << e << "l2: " << l2 << endl;
	l1[0] = std::move(e[1]);
	cout << "l1: " << l1 << "e: " << e << endl;
	system("pause");

	return 0;
}