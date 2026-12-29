#include "HashTable.h"

int HashTable::hash(std::string word)
{
	const char* c_str = word.c_str(); //c_str - metoda, ze stringa robi cost char*
	unsigned long hash = 5381;
	int c; //c-pojedynczy znak
	while (c = *c_str++) //c; wewn¹trz pêtli c=*c_str++
	{
		hash = ((hash << 5) + hash) + c; //prosty algorytm do wyliczenia haszy; hash<<5 to przesuniêcie bitowe o 5
	}
	//if (word == "foo" || word == "bar") hash = 222; // collision test
	return hash % capacity; //zamykamy liczbê w obrêbie capacity
}

bool HashTable::needsResizing()
{
	return (double)size/capacity>0.75; //inaczej mozna zrobic size>(capacity/2)
}

void HashTable::resize()
{
	int oldCapacity = capacity;
	capacity *= 2;
	Element** elements = hashTable;
	hashTable = new Element*[capacity];
	size = 0;
	for (int i = 0; i < capacity; i++)
	{
		hashTable[i] = NULL;
	}
	for (int i = 0; i < oldCapacity; i++)
	{
		if(elements[i] != NULL) { addWord(elements[i]->word); }
	}
	delete[] elements;
}

HashTable::HashTable() : capacity(100000), size(0)
{
	hashTable = new Element*[capacity];
	for (int i = 0; i < capacity; i++)
	{
		hashTable[i] = NULL;
	}
}

void HashTable::addWord(std::string word)
{
	int wordHash = hash(word); //after algorithm word
	Element* element = hashTable[wordHash];
	while (element) 
	{
		if (element->word == word) 
		{ 
			element->value++; //mhm
			return;
		}
		wordHash = (wordHash + 1) % capacity;
		element = hashTable[wordHash];

	}
	//std::cout << "Add new word " << word << " with hash=" << wordHash << "(real=" << hash(word) << ")" << std::endl;
	hashTable[wordHash] = new Element(word);
	size++; 
	if (needsResizing()) resize(); 
}

void HashTable::removeWord(std::string word)
{
    int wordHash = hash(word);
	Element* element = hashTable[wordHash];
	while (element) 
	{
		if (element->word == word) 
		{ 
            break;
		}
		wordHash = (wordHash + 1) % capacity;
		element = hashTable[wordHash];
    }

    if(element == NULL) 
    {
        // brak takiego elementu
        return;
    }

    int indexOfElementWithSameHash = findLastElementWithSameHash(word, wordHash);
	//std::cout << "Index of element with same hash=" << indexOfElementWithSameHash << " (" << hashTable[indexOfElementWithSameHash]->word 
	//    << "), current index=" <<  wordHash << " (" << hashTable[wordHash]->word << ")" << std::endl;
    if (indexOfElementWithSameHash != -1)
    {
        Element* elementWithSameHash = hashTable[indexOfElementWithSameHash];
		//elementWithSameHash->value = 1;
		/*std::cout << "element->value: " << element->value << std::endl;
		std::cout << "elementWithSameHash: " << elementWithSameHash << std::endl;
		std::cout << "elementWithSameHash->value: " << elementWithSameHash->value << std::endl;*/
		element->value = elementWithSameHash->value;
		element->word = elementWithSameHash->word;
		
        delete elementWithSameHash;
        hashTable[indexOfElementWithSameHash] = NULL;
    }
    else
    {
        hashTable[wordHash] = NULL;
        delete element;
    }
	size--;
}

int HashTable::findLastElementWithSameHash(std::string word, int index)
{
	//std::cout << "Now we are looking for the Last Element with the same hash" << std::endl;
	//std::cout << "Our word: " << word<< std::endl;
   
    int wordHash = hash(word);
	//std::cout << "wordHash: "<< wordHash << std::endl;
    index = (index+1) % capacity;
	Element* element = hashTable[index];
	//std::cout << "index: " << index << std::endl;

    int lastIndex = -1;
    while (element)
    {
        if(hash(element->word) == wordHash)
        {
            lastIndex = index;
        }
        index = (index+1) % capacity;
        element = hashTable[index];
		//std::cout << "Element: " << element << std::endl;
    }
	//std::cout << "last index: " << lastIndex << std::endl;
    return lastIndex;
}

int HashTable::getWordCount(std::string word) //ile razy slowo wystepuje w tablicy
{
	int wordHash = hash(word); //after algorithm word
	Element* element = hashTable[wordHash];
	while (element)
	{
		if (element->word == word)
		{
			return element->value;
		}
		wordHash = (wordHash + 1) % capacity;
		element = hashTable[wordHash];

	}
	return 0;
}


HashTable::~HashTable()
{
}
