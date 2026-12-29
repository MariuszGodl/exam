#include <iostream>
#include "FiguraPlaska.h"
#include "Prostokat.h"
#include "Trojkat.h"
#include "Kolo.h"

using namespace std;

int main()
{
	Prostokat p1(5,8);
	Prostokat p2(20, 4);
	cout <<"Obwod p1: "<< p1.Obwod() << endl;
	cout <<"Pole p1: "<< p1.Pole() << endl;
	p2.SetB(7);
	cout <<"Bok prostokata p2: "<< p2.GetB() << endl;
	//p1.Wypisz(); - niedostêpne(protected);

	Trojkat t1(3,4,5);
	cout << t1.GetA() << endl;
	cout << t1.Obwod() << endl;
	cout << t1.Pole() << endl;
	
	Kolo k1(13);
	k1.SetR(5);
	cout << k1.Obwod() << endl;
	cout << "Pole Kola: " << k1.Pole() << endl;

	//trudne zadanie
	FiguraPlaska* tab[3]; //tablica obiektow typu bazowego
	tab[0] = &p1;
	tab[1] = &t1;
	tab[2] = &k1;

	cout << "Pora na wskazniki" << endl;

	for (int i = 0; i < 3; i++) 
	{
		//cout <<"Obwod: "<< tab[i]->Obwod() << endl; //równowa¿ne z zapisem (*tab[i].Obwod();)
		cout << "Obwod "<<i+1<<": "<< (*tab[i]).Obwod() << endl;
		cout <<"Pole " << i+1 << ": " << tab[i]->Pole() << endl;
	}

	system("pause");
	return 0;
}