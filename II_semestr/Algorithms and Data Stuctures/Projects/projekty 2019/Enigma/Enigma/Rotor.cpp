#include "Rotor.h"
#include <algorithm>

Rotor::Rotor(vector<string> permutation, vector<string> turnoverLetters) :
    EnigmaElement(permutation),
    rotorPosition(0),
    shouldMove(false),
    turnoverLetters(turnoverLetters)
{
}

void Rotor::setInitialPosition(std::string letter)
{
    cout << "Rotor initial position: " << letter;
    for (int i=0; i<permutations.size(); i++) {
        if (permutations[i] == letter) {
            cout << ", set position index=" << i << endl;
            rotorPosition = i;
        }
    }
}

void Rotor::moveIfNeeded() {
    if (shouldMove) {
        move();
    }
}

void Rotor::move()
{
//	rotorPosition++;
//    if (rotorPosition == permutations.size()) rotorPosition = 0;

    rotorPosition--;
    if (rotorPosition == -1) rotorPosition = permutations.size() -1;
}

bool Rotor::isTurnoverLetter(string letter) {
    return find(turnoverLetters.begin(), turnoverLetters.end(), letter) != turnoverLetters.end();
}

string Rotor::encode(string letter, map<string, int> &lettersIndices) {
    return encode_move_left(letter, lettersIndices);
}

string Rotor::encode_move_left(string letter, map<string, int> &lettersIndices) {
    //    shouldMove = find(turnoverLetters.begin(), turnoverLetters.end(), letter) != turnoverLetters.end();
        if (lettersIndices.count(letter) == 0) {
            return letter;
        }

        int indexInAlphabet = lettersIndices[letter];
        int indexInRotor = indexInAlphabet + rotorPosition;
        if (indexInRotor >= permutations.size()) {
            indexInRotor %= permutations.size();
        }
        cout << "Rotor input: " << letter << ", output: " << permutations[indexInRotor] << ", shouldMove=" << shouldMove << ", position: " << rotorPosition << endl;
        return permutations[indexInRotor];
}

string Rotor::encode_move_right(string letter, map<string, int> &lettersIndices) {
    //    shouldMove = find(turnoverLetters.begin(), turnoverLetters.end(), letter) != turnoverLetters.end();
        if (lettersIndices.count(letter) == 0) {
            return letter;
        }
        int indexInAlphabet = lettersIndices[letter];
        int indexInRotor = indexInAlphabet - rotorPosition;
        if (indexInRotor < 0) {
            indexInRotor =  permutations.size() - (rotorPosition-indexInAlphabet);
        }
        cout << "Rotor input: " << letter << ", output: " << permutations[indexInRotor] << ", shouldMove=" << shouldMove << ", position: " << rotorPosition << endl;
        return permutations[indexInRotor];
}
