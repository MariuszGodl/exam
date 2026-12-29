#include "Enigma.h"
#include "Rotor.h"
#include "Reflector.h"
#include <iostream>
#include <string>
#include <vector>
#include <map> //slownik w C++
using namespace std;


class Application {
public:
    void run() {
        readEnigmaDefinition();
        performTasks();
    }
private:
    void readEnigmaDefinition() {
        readAlphabet();
        readRotors();
        readReflectors();
    }

    void readAlphabet() {
        cin >> numberOfAlphabetLetters;
        vector<string> alphabet = readLetters(numberOfAlphabetLetters);
        enigma.setAlphabet(alphabet);
    }

    void readRotors() {
        int numberOfRotors;
        cin >> numberOfRotors;
        for (int i=0; i<numberOfRotors; i++) {
            vector<string> permutation = readLetters(numberOfAlphabetLetters);
            vector<string> turnoverLetters = readTurnoverLetters();
            Rotor rotor(permutation, turnoverLetters);
            enigma.addRotor(rotor);
        }
    }

    void readReflectors() {
        int numberOfReflectors;
        cin >> numberOfReflectors;
        for (int i=0; i<numberOfReflectors; i++) {
            vector<string> permutation = readLetters(numberOfAlphabetLetters);
            Reflector reflector(permutation);
            enigma.addReflector(reflector);
        }
    }

    vector<string> readTurnoverLetters() {
        int numberOfTurnoverLetters;
        cin >> numberOfTurnoverLetters;
        vector<string> turnoverLetters = readLetters(numberOfTurnoverLetters);
        return turnoverLetters;
    }

    vector<string> readLetters(int numberOfLetters) {
        vector<string> letters;
        for (int i=0; i<numberOfLetters; i++) {
            string letter;
            cin >> letter;
            letters.push_back(letter);
        }
        return letters;
    }

    void performTasks() {
        int numberOfTasks;
        cin >> numberOfTasks;
        for (int i=0; i<numberOfTasks; i++) {
            performTask();
        }
    }

    void performTask() {
        enigma.reset();
        int numberOfRotors;
        cin >> numberOfRotors;
        cout << "Number of rotors: " << numberOfRotors << endl;
        for (int i=0; i<numberOfRotors; i++) {
            int rotorIndex;
            string initialPosition;
            cin >> rotorIndex >> initialPosition;
            enigma.setupRotor(rotorIndex, initialPosition);
        }

        int reflectorIndex;
        cin >> reflectorIndex;
        enigma.setupReflector(reflectorIndex);

        string text = readTextToEncode();
        string encoded = enigma.encodeText(text);
        cout << endl << encoded << endl;
    }

    string readTextToEncode() {
        string text = "";
        string textFragment = "";
        while(textFragment.length() == 0 || textFragment[textFragment.length()-1] != '$') {
            cin >> textFragment;
            text += textFragment;
        }
        return text;
    }

    int numberOfAlphabetLetters;
    Enigma enigma;
};



int main()
{
    Application app;
    app.run();
	return 0;
}
