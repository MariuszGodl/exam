#include <cstdlib>
#include <iostream>
#include <string>
#include "Hash.h"

using namespace std;

int main(int argc, char** argv)
{
	//int index;

	Hash hashObject;
	string name = "";
	
	hashObject.addItem("Daro","Sword");
	hashObject.addItem("Jaro", "Experiment");
	hashObject.addItem("Rafal	", "Drugs");
	hashObject.addItem("Janek", "Car");

	//hashObject.printTable(); 
	//hashObject.printItemsInIndex(8);

	while (name != "q")
	{
		cout << "Search for: ";
		cin >> name;
		if (name != "q")
		{
			hashObject.findDrink(name);
		}
	}

	//index = hashObject.myData("Paula");
	//cout << "index = " << index << endl;


	system("pause"); //TODELETE
	return 0;
}
