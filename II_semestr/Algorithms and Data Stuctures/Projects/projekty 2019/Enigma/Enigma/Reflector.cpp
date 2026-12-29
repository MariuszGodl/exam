#include "Reflector.h"

Reflector::Reflector(vector<string> permutation) : EnigmaElement(permutation) {
}

string Reflector::encode(string letter, map<string, int> &lettersIndices) {
    if (lettersIndices.count(letter) == 0) {
        return letter;
    }
    int indexInAlphabet = lettersIndices[letter];
    cout << "Reflector input: " << letter << ", output: " << permutations[indexInAlphabet] << endl;

    return permutations[indexInAlphabet];
}
