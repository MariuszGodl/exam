#include <iostream>
#include "zadanie.h"
#include "Prostokat.h"
#include "trojkat.h"
#include "kolo.h"

using namespace std;

int main()
{
	Prostokat p1(2,3);
	Trojkat t1(1, 3, 5);

	p1.Obwod();
	t1.Obwod();

	cout << p1;
	cout << t1;

	FiguraPlaska* tablica[2];
	tablica[0] = &p1;
	tablica[1] = &t1;

	for (int i = 0; i < 2; i++) {
		tablica[i]->Obwod();
	}




	
	system("pause");
	return 0;

}