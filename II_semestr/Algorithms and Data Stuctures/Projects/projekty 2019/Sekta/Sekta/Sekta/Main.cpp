#include <iostream>
using namespace std;

int find(int ilosc_osob, int ktora_osoba)
{
	int wynik; //miejsce w krêgu
	int *sekta = new int[ilosc_osob]; //dynamiczne alokowanie tablicy
	for (int j = 0; j < ilosc_osob; j++) //wypelniamy tablicê
	{
		sekta[j] = j + 1;
	}

	//zamieniamy liczby ujemne na dodatnie
	if (ktora_osoba < 0) {
		int pom = ktora_osoba;
		ktora_osoba = ilosc_osob + ktora_osoba + 1;
		//cout << "Zamiana: " << pom << " -> " << ktora_osoba << endl;
	}

	//wyznaczamy kto zostaje
	int pomocnicza = 0; 
	int kill = 0;
	int m = 0;

	while (true) 
	{
		if (sekta[m] != 0) pomocnicza++;
		if (pomocnicza == 2) // zmienna pomocnicza - ginie co druga osoba
		{ 
			//zabicie
			sekta[m] = 0;
			kill++;
				if (kill == ktora_osoba)
				{
					wynik = m+1;
					delete[] sekta;
					return wynik;
				}
			pomocnicza=0;
		}
		m++; 
		if( m>= ilosc_osob) m = 0;	
	}	
}

int main()
{
	int number, n, k; //liczba linii; ilosc osob w krêgu; która osoba zginie jako k-ta
	cin >> number;
	for (int i=0; i<number; i++) 
	{
		cin >> n >> k;
		cout << endl;
		cout << find(n, k) << endl;
		cout << endl;

	}

	system("pause");
	return 0;
}