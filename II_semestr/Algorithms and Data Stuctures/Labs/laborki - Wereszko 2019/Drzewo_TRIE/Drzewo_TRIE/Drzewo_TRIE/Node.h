#pragma once
#include "Word.h"
#include <memory>
#include <string>
#include <iostream>
#include <unordered_map>
using namespace std;
class Node
{
public:
//	unique_ptr<Node> children[26]; //(unikalny) inteligentny wskaŸnik (sam siê usuwa)
//  unordered_map<char, unique_ptr<Node> > children;
	unordered_map<char, Node*> children;
	Word* word;
	char letter;
	void addNode(string englishWord, string polishWord);
	Node(char);
	~Node();
};

