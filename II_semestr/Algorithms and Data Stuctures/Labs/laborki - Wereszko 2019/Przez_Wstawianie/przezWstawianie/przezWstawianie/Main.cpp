#include <iostream>
#include <cstdlib>
#include <string>

using namespace std;

int compare(string A, string B)
{
	if (A.size() < B.size()) return -1;
	else if (B.size() < A.size()) return 1;
	else //if (B.size() == A.size())
	{
		for (size_t i = 0; i < A.size(); i++) {
			if (A[i] > B[i]) return 1;
			else if (A[i] < B[i]) return -1;
			
		}
		return 0;
	}
}

void sortowaniebabelkowe(string tab[], int size)
{

	for (int i = 0; i < size; i++)
	{
		for (int j = 0; j < size - 1; j++)
		{
			if (compare(tab[j], tab[j + 1]) == 1)
			{
				//swap(tab[j], tab[j + 1]);
				string tmp = tab[j];
				tab[j] = tab[j + 1];
				tab[j + 1] = tmp;
			}


		}
	}

}

void Sortowanie(string tab[], int size) //sortowanie przez wstawianie
{
	string temp;
	int j;

	for (int i = 1; i < size; i++)
	{
		temp = tab[i];

		for (j = i - 1; j >= 0 && compare(tab[j], temp) == 1; j--) //tab[j].size() > temp.size()
		{
			tab[j + 1] = tab[j];
		}

		tab[j + 1] = temp;
	}
}

int main()
{
	int ile;
	cin >> ile;

	string *tablica; //dynamiczna alokacja tablicy
	tablica = new string[ile];

	for (int i = 0; i < ile; i++) //wczytywanie  liczb do tablicy
	{
		cin >> tablica[i];
		//getline(cin, tablica[i]);
	}

	/*cout << "Przed posortowaniem: " << endl;
	for (int i = 0; i < ile; i++) //wczytywanie losowych liczb do tablicy
	{
		cout << tablica[i] << " ";
	}*/

	//cout << endl;

	//sortowaniebabelkowe(tablica, ile);
	Sortowanie(tablica, ile);

	/*cout << "Po posortowaniu: " << endl;*/
	for (int i = 0; i < ile; i++) //wczytywanie losowych liczb do tablicy
	{
		cout << tablica[i] << "\n";
	}

	delete[] tablica;

	//system("pause");
	return 0;
}
