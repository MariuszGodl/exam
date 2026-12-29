#include <iostream>
#include "Heap.h"

void menu(Heap * heap, Vector * heapArray, char option, bool &maximum)
{
	if (option == '+')
	{
		int number;
		std::cin >> number;
		heapArray->push_back(number);
		heap->addToHeap(heapArray, maximum);
	}
	else if (option == '-')
	{
		heap->deleteFromHeap(heapArray, maximum);
		heapArray->pop_back();
	}
	else if (option == 'r')
	{
		for(int i = 0; i < heap->getSize(); i++)
		{
			heapArray->pop_back();
		}
		int numbers;
		std::cin >> numbers;
		for(int i = 0; i < numbers; i++)
		{
			int number;
			std::cin >> number;
			heapArray->push_back(number);
		}
		heap->bulidHeap(heapArray, maximum);
	}
	else if (option == 's')
	{
		if (maximum)
		{
			maximum = false;
			heap->convertHeap(heapArray, maximum);
		}
		else
		{
			maximum = true;
			heap->convertHeap(heapArray, maximum);
		}
	}
	else if (option == 'p')
	{
		heap->printHeap(heapArray);
	}

}
int main()
{
	auto * heap = new Heap;
	auto * heapArray = new Vector;
	bool maximum = true;
	char option = 0;
	while (option != 'q')
	{
		std::cin >> option;
		menu(heap, heapArray, option, maximum);
	}
	delete heap;
	delete heapArray;
	return 0;
}
