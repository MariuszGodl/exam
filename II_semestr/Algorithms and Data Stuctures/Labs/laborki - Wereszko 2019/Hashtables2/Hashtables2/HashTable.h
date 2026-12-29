#pragma once
#include <string>
#include "Element.h"
#include <iostream>

class HashTable
{
private:
	Element** hashTable; //tablica przechowujaca wskazniki na Element
	int size;
	int capacity;
	int hash(std::string word); 
	bool needsResizing();
	void resize();
	int findLastElementWithSameHash(std::string word, int index);
public:
	HashTable();
	void addWord(std::string word);
	void removeWord(std::string word);
	int getWordCount(std::string word);
	~HashTable();
};

