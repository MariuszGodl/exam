#include <iostream>
#include <time.h>
#include <windows.h>

using namespace std;

void quicksort(int *tablica , int lewy, int prawy) //zasada partycjonowania - dwie liczby p, q
{
	int v = tablica[(lewy+prawy)/2]; //pivot=oœ tablicy, "œrodek"
	int i, j, x; //lewy, prawy - to nasze p,q; x-zmienna pomocnicza
	i = lewy;
	j = prawy;

	do {
		while (tablica[i] < v) i++;
		while (tablica[j] > v) j--;
		if (i <= j) 
		{
			x = tablica[i];
			tablica[i] = tablica[j];
			tablica[j] = x;
			i++;
			j--;
		}
	} while (i <= j);

	if (j > lewy) quicksort(tablica, lewy, j);
	if (i < prawy) quicksort(tablica, i, prawy);
}

int main() 
{
	int ile;
	cin >> ile;

	cout << "Porownanie czasow sortowania!" << endl;

	int *tablica; //dynamiczna alokacja tablicy
	tablica = new int[ile];

	srand(time(NULL)); //generator liczb losowych
	
	cout << "Przed posortowaniem: " << endl;
	for (int i = 0; i < ile; i++) //wczytywanie losowych liczb do tablicy
	{
		tablica[i] = rand() % 100000 + 1;
		cout << tablica[i] << " ";
	}

	
	quicksort(tablica, 0, ile - 1);

	cout << "Po posortowaniu: " << endl;
	for (int i = 0; i < ile; i++) //wczytywanie losowych liczb do tablicy
	{
		cout << tablica[i] << " ";
	}

	delete[] tablica; 

	system("pause");
	return 0;
}