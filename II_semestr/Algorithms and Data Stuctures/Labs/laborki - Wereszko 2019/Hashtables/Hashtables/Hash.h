#pragma once
#include <string>
#include <cstdlib>
#include <iostream>
using namespace std;

class Hash
{
private:
	static const int tableSize = 40; 
	struct item {
		string name;
		string drink;
		item* next;
	};
	item* hashTable[tableSize];

public:
	Hash();
	int myData(string key);
	void addItem(string name, string drink);
	int numberOfItemsInIndex(int index);
	void printTable();
	void printItemsInIndex(int index);
	void findDrink(string name);
	~Hash();
};
