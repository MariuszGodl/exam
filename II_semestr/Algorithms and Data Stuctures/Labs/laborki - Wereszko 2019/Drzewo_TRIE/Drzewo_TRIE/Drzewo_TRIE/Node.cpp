#include "Node.h"


void Node::addNode(string englishWord, string polishWord)
{
	if (word == NULL) {
		word = new Word(englishWord, polishWord);
	}
	else {
		//cout << "Sprawdzenie polish: " << word->polishWord << endl;
		//cout <<"Sprawdzenie english: " <<word->englishWord<<endl;
		
		word->englishWord = englishWord;
		word->polishWord = polishWord;
	}
}

Node::Node(char letter) : letter(letter), word(NULL)
{

}


Node::~Node()
{
	if (word != NULL) delete word;
	unordered_map<char, Node*>::iterator it = children.begin();
	while (it != children.end())
	{
		delete it->second;
		it++;
	}
}
