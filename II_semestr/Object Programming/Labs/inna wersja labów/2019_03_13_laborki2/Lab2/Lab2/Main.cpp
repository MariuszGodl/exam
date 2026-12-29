//#include <initializer_list>
#include <iostream>
#include <string>
#include "Book.h"
#include "Library.h"
using namespace std;

int main(int argc, char** argv) {
	string a = "Dzieci Hurina", t = "Wladca Pierscieni";
	Book e;
	cout << "e: " << e << endl;
	Book b1 = { a, t };
	cout << "b1: " << b1 << endl;
	Book b2 = { "Niedokonczone opowiesci","Tom Bombadil" };
	cout << "b2: " << b2 << endl;
	Book b3 = b1;
	cout << "b3: " << b3 << " b1: " << b1 << endl;

	e = std::move(b2);
	cout << "e: " << e << " b2:" << b2 << endl;
	e.SetAuthor("J.R.R. Tolkien");
	cout << "e: " << e << endl;
	e.SetTitle("Hobbit. Tam i z powrotem");
	cout << "e: " << e << endl;

	cout << "-----------------------------" << endl;

	Library e;
	cout << "e: " << e << endl;
	//3-5 ksi¹¿ek
	Library l1 = { {"Niezgodna", "W. Roth"},
	{"Prosto z serca", "Charles Martin"},
	{"Niewidzialna gra", "R. Koœciuszko"} };
	cout << "l1: " << l1 << endl;
	Library l2(2);
	cout << "l2: " << l2 << endl;
	l2[0] = { "Tajemnica skarbu", "G. Stilton" };
	l2[1] = { "Garfield", "Garfield" };
	cout << "l2: " << l2 << endl;
	//e = std::move(l2);
	cout << "e: " << e << " l2: " << l2 << endl;
	//l1[0] = std::move(e[1]);
	cout << "l1: " << l1 << " e: " << e << endl;
	
	system("pause");
	return 0;
}