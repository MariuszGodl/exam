#include "Vector.h"

Vector::Vector()
{
	this->usage = INITIAL_USAGE;
	this->array = new int[usage];
}
void Vector::push_back(int number)
{
	if (size == usage)
	{
		usage *= 2;
		int * temp = new int[usage];
		for (int i = 0; i < size; i++)
		{
			temp[i] = array[i];
		}
		delete[] array;
		array = temp;
	}
	array[size] = number;
	size++;
}
void Vector::pop_back()
{
	size--;
}
Vector::~Vector()
{
	delete[] array;
}


