#include <iostream>
#include "Book.h"

using namespace std;

int main(int argc, char **argv)
{
	string a = "H. Sienkiewicz", t = "W pustyni i w puszczy";
	Book e;
	cout << "e: " << e << endl;
	Book b1 = { a, t };
	cout << "b1: " << b1 << endl;
	Book b2 = { "A. Mickiewicz", "Pan Tadeusz" };
	cout << "b2: " << b2 << endl;
	Book b3 = b1;
	cout << "b3: " << b3 << " b1: " << b1 << endl;
	e = std::move(b2);
	cout << "e: " << e << " b2: " << b2 << endl;
	e.SetAuthor("J. Kowalski");
	cout << "e: " << e << endl;
	e.SetTitle("Teksty do szuflady");
	cout << "e: " << e << endl;
	system("pause");

	return 0;
}
