#include <iostream>
#include "Library.h"
#include "Book.h"

using namespace std;

int main(int argc, char **argv)
{
	// kod testuj¹cy z pliku PDF
	Library e;
	cout << "e: " << e << endl;
	//3-5 ksi¹¿ek
	Library l1 = 
	{ 
		{"H. Sienkiewicz", "W pustyni i w puszczy"},
		{"A. Mickiewicz", "Pan Tadeusz"},
		{"J. Kowalski", "Teksty do szuflady"} 
	};
	cout << "l1: " << l1 << endl;
	Library l2(2);
	cout << "l2: " << l2 << endl;
	l2[0] = { "J.D. Salinger", "Buszujacy w zbozu" };
	l2[1] = { "Bruce Eckel", "Thinking in C++" };
	cout << "l2: " << l2 << endl;
	e = std::move(l2);
	cout << "e: " << e << "l2: " << l2 << endl;
	l1[0] = std::move(e[1]);
	cout << "l1: " << l1 << "e: " << e << endl;

	return 0;
}
