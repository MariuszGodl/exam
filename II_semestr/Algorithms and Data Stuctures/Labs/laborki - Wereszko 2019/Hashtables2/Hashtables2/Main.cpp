#include <iostream>
#include <string>
#include "HashTable.h"
#include <sstream>
#include <vector>

using namespace std;

HashTable table;

void input(string inputWord) 
{
	//cout << "slowo: " << inputWord << endl;
	if (inputWord[0] == '?')
	{
		string word = inputWord.substr(1, inputWord.length() - 1);
		cout << table.getWordCount(word) << endl; //cout << "Count: " << table.getWordCount(word)<< endl;
	}
	else if (inputWord[0] == '-')
	{
		string word = inputWord.substr(1, inputWord.length() - 1);
		table.removeWord(word);
	}
	else table.addWord(inputWord);
}

int main()
{
	string inputLine;

	//string text; //pobieranie calego tekstu

	//bool textInputFinished = false;

	/*while (!textInputFinished) 
	{
		getline(std::cin, text);
		if (text.length() >= 1 && (text[0] == '?' || text[0] == '-')) {
			textInputFinished = true;
		}

		stringstream ssin(text); //ssin - string stream input  
		while (ssin.good())
		{
			string element;
			ssin >> element;
			if(textInputFinished==false) table.addWord(element);
			else input(element);
		}
	}*/

	while (inputLine != "q")
	{
		cin >> inputLine;
		input(inputLine);
	}

	//system("pause"); //TODELETE
	return 0;
}

/*
    * W Main.cpp:15 zamienilem wczytywanie tekstu przez "cin" na "getline", poniewaz pierwszy sposob sprawial, ze wczytywane bylo tylko pierwsze slowo z calego tekstu
    * W Element.cpp:3 dodalem inicjalizację pola "value" na 1 (tworząc pierwszy raz obiekt Element wiemy, że pojawił się on min. jeden raz)
*/
