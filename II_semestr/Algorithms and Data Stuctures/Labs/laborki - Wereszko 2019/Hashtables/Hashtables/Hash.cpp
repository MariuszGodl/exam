#include "Hash.h"
#include <cstdlib>
#include <iostream>
#include <string>

//DEF, IFNDEF

using namespace std;


Hash::Hash()
{
	for (int i = 0; i < tableSize; i++) 
	{
		hashTable[i] = new item;
		hashTable[i]->name = "empty";
		hashTable[i]->drink = "empty";
		hashTable[i]->next = NULL;
	}
}

int Hash::myData(string key)
{
	int hash = 0;
	int index = 0;

	index = key.length();

	for (int i = 0; i < key.length(); i++)
	{
		hash = (hash + (int)key[i]) * 17;
	}

	index = hash % tableSize; //453/100=4 r 53

	/*cout << "key[0] = " << (int) key[0] << endl;
	cout << "key[1] = " << (int) key[1] << endl;
	cout << "key[2] = " << (int) key[2] << endl;
	cout << "key[3] = " << (int) key[3] << endl;*/

	return index;
}

void Hash::addItem(string name, string drink)
{
	int index = myData(name);
	if (hashTable[index]->name == "empty")
	{
		hashTable[index]->name = name;
		hashTable[index]->drink = drink;
	}
	else
	{
		item* ptr = hashTable[index];
		item* newptr = new item;
		newptr->name = name;
		newptr->drink = drink;
		newptr->next = NULL;
		while (ptr->next != NULL) 
		{
			ptr = ptr->next;
		}
		ptr->next = newptr;
	}
}

int Hash::numberOfItemsInIndex(int index)
{
	int count = 0;
	if (hashTable[index]->name == "empty")
	{
		return count;
	}
	else
	{
		count++;
		item* ptr = hashTable[index];
		while (ptr->next != NULL)
		{
			count++;
			ptr = ptr->next;
		}
	}
	return count;	
}

void Hash::printTable()
{
	int number;
	for (int i=0; i<tableSize; i++) 
	{
		number = numberOfItemsInIndex(i);
		cout << "------------------\n";
		cout << "Index = " << i << endl;
		cout << hashTable[i]->name << endl;
		cout << hashTable[i]->drink << endl;
		cout << "# of items = " << number << endl;
		cout << "------------------\n";

	}
}

void Hash::printItemsInIndex(int index)
{
	item* ptr = hashTable[index];
	if (ptr->name == "empty") 
	{
		cout << "Index = " << index << " is empty" << endl;
	}
	else
	{
		cout << "Index = " << index << " contains the following item(s)" << endl;
		while (ptr != NULL)
		{
			cout << "-----------------\n";
			cout << ptr->name << endl;
			cout << ptr->drink << endl;
			cout << "-----------------\n";
			ptr = ptr->next;
		}
	}
}

void Hash::findDrink(string name)
{
	int index = myData(name);
	bool foundName = false;
	string drink;
	
	item* ptr = hashTable[index]; 
	while (ptr != NULL) 
	{
		if (ptr->name == name)
		{
			foundName = true;
			drink = ptr->drink;
		}
		ptr = ptr->next;
	}
	if (foundName == true)
	{
		cout << "Favourite drink = " << drink << endl;
	}
	else
	{
		cout << name << "'s info was not found in the hash table" << endl;
	}

}


Hash::~Hash()
{
}
