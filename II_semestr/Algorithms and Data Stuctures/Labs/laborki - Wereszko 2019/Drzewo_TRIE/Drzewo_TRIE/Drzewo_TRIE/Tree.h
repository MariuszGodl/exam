#pragma once
#include <string>
#include "Node.h"
#include <iostream>
using namespace std;

class Tree
{
private:
	Node* root;
	void printWords(Node*);
public:
	Tree();
	void addNewWord(string englishWord, string polishWord);
	void translate(string englishWord);
	void findWords(string prefix);
	~Tree();
};

