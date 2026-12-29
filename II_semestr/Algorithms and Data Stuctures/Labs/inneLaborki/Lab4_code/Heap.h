#ifndef HEAP_HEAP_H
#define HEAP_HEAP_H

#include <iostream>
#include "Vector.h"
class Heap
{
private:
	int size = 0;
public:
	void heapify(Vector *v, int i, bool &maxHeap);
	void heapifyUp(Vector *v, int i, bool &maxHeap);
	void convertHeap(Vector *v, bool &maxHeap);
	void bulidHeap(Vector *v, bool &maxHeap);
	void printHeap(Vector *v);
	void deleteFromHeap(Vector *v, bool &maxHeap);
	void addToHeap(Vector *v, bool &maxHeap);
	void setSize(int size);
	int getSize() const;
};

#endif //HEAP_HEAP_H
