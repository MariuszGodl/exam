#include "Heap.h"

void Heap::heapify(Vector *v, int i, bool &maxHeap)
{
	int anchor = i;
	int left = 2 * i + 1;
	int right = 2 * i + 2;
	if(maxHeap)
	{
		if (left < this->getSize() && v->array[left] > v->array[anchor])
			anchor = left;

		if (right < this->getSize() && v->array[right] > v->array[anchor])
			anchor = right;
	}
	else
	{
		if (left < this->getSize() && v->array[left] < v->array[anchor])
			anchor = left;

		if (right < this->getSize() && v->array[right] < v->array[anchor])
			anchor = right;
	}
	// If not root
	if (anchor != i) {
		int temp = v->array[anchor];
		v->array[anchor] = v->array[i];
		v->array[i] = temp;

		heapify(v,anchor, maxHeap);
	}
}

void Heap::heapifyUp(Vector *v, int i, bool &maxHeap)
{
	int parent = (i - 1) / 2;
	if (v->array[parent] >= 0)
	{
		if ((maxHeap && v->array[i] > v->array[parent]) || (!maxHeap && v->array[i] < v->array[parent]))
		{
			int temp = v->array[i];
			v->array[i] = v->array[parent];
			v->array[parent] = temp;
			heapifyUp(v, parent, maxHeap);
		}
	}
}
void Heap::convertHeap(Vector *v, bool &maxHeap)
{
	for (int i = (this->getSize() - 2) / 2; i >= 0; --i)
	{
		heapify(v, i, maxHeap);
	}
}
void Heap::bulidHeap(Vector *v, bool &maxHeap)
{
	this->setSize(v->size);
	int startIndex = (v->size / 2) - 1;
	for (int i = startIndex; i >=0 ; i--)
	{
		heapify(v, i, maxHeap);
	}
}

void Heap::deleteFromHeap(Vector *v, bool &maxHeap)
{
	std::cout << v->array[0] << std::endl;
	int lastNumber = v->array[this->getSize() - 1];
	v->array[0] = lastNumber;
	this->setSize(this->getSize() - 1);
	heapify(v, 0, maxHeap);
}

void Heap::addToHeap(Vector *v, bool &maxHeap)
{
	this->setSize(this->getSize() + 1);
	heapifyUp(v, size - 1, maxHeap);
}

void Heap::printHeap(Vector *v)
{
	for (int i = 0; i < size; ++i)
	{
		std::cout << v->array[i] << " ";
	}
	std::cout << std::endl;
}

void Heap::setSize(int size)
{
	this->size = size;
}

int Heap::getSize() const
{
	return size;
}


