#include "Tree.h"
#include <memory>

void Tree::printWords(Node* tmpNode)
{
	if (tmpNode->word != NULL) {
		printf("%s\n",tmpNode->word->polishWord.c_str()); //%s to string; c_str zamienia ze stringa na typ const char*
	}
    //unordered_map<char, unique_ptr<Node> >::iterator it = tmpNode->children.begin(); //inicjalizujemy iterator
	unordered_map<char, Node*>::iterator it = tmpNode->children.begin();
    while(it != tmpNode->children.end())
    {
        printWords(it->second); //drugi element z pary klucz - wartosc (second, czyli wartosc)
        it++;
    }
}

Tree::Tree()
{
	root = new Node('\0'); //'\0' przechowuje puste znaki
}

void Tree::addNewWord(string englishWord, string polishWord)
{
	Node* node = root; //node jest root node'm
	for (int i = 0; i < englishWord.length(); i++) {
		char singleLetter = englishWord[i]; 
		int index = singleLetter - 'a';
        if (node->children.count(index) == 0) {
            node->children[index] = new Node(singleLetter); //make_unique dziala jak new; jest dla inteligentnych wskaŸników
		}
		node = node->children[index]; //get() pozwala przypisaæ zwykly wskaznik do uniq pointera
	}
	node->addNode(englishWord, polishWord);
}

void Tree::translate(string englishWord)
{
	Node* node = root;
	for (int i = 0; i < englishWord.length(); i++) {
		char singleLetter = englishWord[i];
		int index = singleLetter - 'a';
        if (node->children.count(index) == 0) {
			printf("-\n");
			//cout << "-" << endl;
			return;
		}
		node = node->children[index]; 
	}
	if (node->word == NULL) {
		printf("-\n");
	}
	else { 
		printf("%s\n", node->word->polishWord.c_str()); 
		//cout << node->word->polishWord << endl;
	}
		
}

void Tree::findWords(string prefix)
{
	Node* node = root;
	for (int i = 0; i < prefix.length(); i++) { //prefix - przedrostek
		char singleLetter = prefix[i]; 
		int index = singleLetter - 'a';
        if (node->children.count(index) == 0) {
			printf("-\n");
			return;
		}
		node = node->children[index];
	}
	printWords(node);
}

Tree::~Tree()
{
	delete root;

}
