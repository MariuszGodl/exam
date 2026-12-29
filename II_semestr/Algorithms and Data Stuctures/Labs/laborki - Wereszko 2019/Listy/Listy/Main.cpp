#include <iostream>
#include "linkedList.h"
#include <cassert>
using namespace std;


int main()
{


	/*
	list1.Insert(5,0); 
	assert(list1.Get(0)==5);
	list1.Insert(7, 1);
	assert(list1.Get(0)==5&&list1.Get(1)==7); 
	list1.Delete(0);
	list1.Insert(88,0);
	assert(list1.Get(0) == 88 && list1.Get(1) == 7);
	cout << list1.Get(0) << endl;
	cout << list1.Get(1) << endl;*/

	char sign=0;
	int key, index;
	linkedList list1;

	while (sign != 'q')
	{
		cin >> sign;
		if (sign == 'i') {
			cin >> key >> index;
			list1.Insert(key, index);
		}
		else if (sign == 'd') {
			cin >> index;
			list1.Delete(index);
		}
		else if (sign == 'g') {
			cin >> index;
			cout<<list1.Get(index)<<endl;
		}
	}
	return 0;
}