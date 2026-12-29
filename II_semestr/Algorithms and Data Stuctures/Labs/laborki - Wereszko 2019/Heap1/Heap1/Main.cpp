
#include <iostream>

using namespace std;

int position = 0;

int Parent(int i)
{
	return i / 2; //czy c++ automatycznie zaokr¹gla w dol?
}

int Left(int i)
{
	return i * 2;
}

int Right(int i)
{
	return (i * 2) + 1;
}

void Heapify(int A[], int i, int size) //naprawia strukturê kopca
{
	int maxps; //o co chodzi?
	int L = Left(i);
	int R = Right(i);
	if (L <= size && A[L - 1] > A[i - 1])
	{
		maxps = L;
	}
	else maxps = i;

	if (R <= size && A[R - 1] > A[maxps - 1])
	{
		maxps = R;
	}
	if (maxps != i)
	{
		int pom = A[i - 1];
		A[i - 1] = A[maxps - 1];
		A[maxps - 1] = pom;
		Heapify(A, maxps, size);
	}
}

void BuildHeap(int A[], int size)
{
	for (int i = Parent(size); i > 0; i--)
	{
		Heapify(A, i, size);
	}

}

void Fill(int A[], int size)
{
	for (int i = 0; i < size; i++)
	{
		A[i] = 0;
	}
}

void Insert(int x, int A[], int pos)
{
	A[pos] = x; //A[pos+1]?
	pos++;
	int v = pos;
	while ((v != 1) && (A[Parent(v)] < A[v]))
	{
		swap(A[Parent(v)], A[v]);
		v = Parent(v);
	}
}

	int main()
	{
		int size = 0;
		int v;
		char opcja = 'a';
		int A[100000];

		Fill(A, 100000);

		while (opcja != 'q')
		{
			cin >> opcja;
			switch (opcja)
			{
			case('+'):
				cin >> v;
				Insert(v, A, position);
				size++;
				BuildHeap(A, size);
				break;
			case('-'):
				size--;
				//TODO
				//size--;
				break;
			case('p'):
				for (int i = 0; i < size; i++)
				{
					cout << A[i] << endl;
				}
				break;
			case('r'):
				cin >> v;
				size = v;
				for (int b = 0; b < v; b++)
				{
					cin >> A[b];
				}
				break;
			case('s'):
				break;
			}
			/*for (int k = size; k >0; k--)
			{
				cout << A[k];
			}
			cout << endl;*/
		}

		system("pause");
		return 0;
	}

	/*void HeapSort(int A[], int size)
{
	BuildHeap(A, size);
	for (int i = size; i > 1; i--)
	{
		int pom = A[i - 1];
		A[i - 1] = A[0];
		A[0] = A[i - 1];
		Heapify(A, 1, i - 1);
	}
}*/