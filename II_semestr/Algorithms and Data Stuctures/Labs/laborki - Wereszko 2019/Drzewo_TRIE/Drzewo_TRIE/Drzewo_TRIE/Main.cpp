#include <iostream>
#include "Tree.h"

using namespace std;

int main()
{
	Tree tree;
	char character;
	string englishWord, polishWord;

	while(true) 
	{
		cin >> character; 
		//scanf
		if (character == '+') {
			cin >> englishWord >> polishWord;
			tree.addNewWord(englishWord, polishWord);
		}
		else  if (character == '?') {
			cin >> englishWord;
			tree.translate(englishWord);
		}
		else  if (character == '*') {
			cin >> englishWord;
			tree.findWords(englishWord);
		}
	}

	/*tree.addNewWord("dog","pies");
	tree.addNewWord("doggie", "piesek");
	tree.translate("dog");
	tree.translate("machine");
	tree.findWords("do");*/

	return 0;
}