#include "Enigma.h"
#include <algorithm>

Enigma::Enigma() {}

void Enigma::setAlphabet(vector<string> alphabet) {
    this->alphabet = alphabet;
    for (int index=0; index<alphabet.size(); index++) {
        std::string letter = alphabet[index];
        lettersIndices[letter] = index;
    }
}

void Enigma::addRotor(Rotor rotor) {
    rotors.push_back(rotor);
}

void Enigma::addReflector(Reflector reflector) {
    reflectors.push_back(reflector);
}

std::string Enigma::encodeText(std::string text) {
    string encodedText = "";
    for(string character : splitText(text)) {
//        moveRotors();
        string encodedChar = encodeCharacter(character);
        encodedText += encodedChar;
        moveRotors();
    }
    return encodedText;
}

void Enigma::reset() {
    cout << endl << "== RESET ENIGMA ==" << endl;
    configuredRotors.clear();
    configuredReflector = -1;
}

void Enigma::setupRotor(int index, string initialPosition) {
    Rotor rotor = rotors[index];
    rotor.setInitialPosition(initialPosition);
    configuredRotors.push_back(rotor);
}

void Enigma::setupReflector(int index) {
    configuredReflector = index;
}

std::string Enigma::encodeCharacter(std::string character) {
//    int i = 0;
    for (Rotor& rotor : configuredRotors) {
//        if (i == 0) {
//            rotors[rotorIndex].move();
//        } else if(rotors[rotorIndex].isTurnoverLetter(character)) {
//            rotors[rotorIndex].move();
//        }
//        i++;
        character = rotor.encode(character, lettersIndices);
    }
    character = reflectors[configuredReflector].encode(character, lettersIndices);

    for (int i=configuredRotors.size()-1; i>=0; i--) {
        character = configuredRotors[i].encode(character, lettersIndices);
    }
    return character;
}


void Enigma::moveRotors() {
    Rotor& firstRotor = configuredRotors[0];
    firstRotor.move();

    for (int i=1; i<configuredRotors.size(); i++) {
        Rotor& rotor = configuredRotors[i];
        rotor.moveIfNeeded();
    }
}


vector<std::string> Enigma::splitText(std::string text) {
    vector<string> textLetters;
    remove_if(text.begin(), text.end(),
                   [](char c){
                      return isspace(static_cast<unsigned char>(c));
                   });
    text = text.substr(0, text.length()-1);
    int singleLetterLength = alphabet[0].length();
    int numberOfLetters = text.length() / singleLetterLength;
    for (int i = 0; i<numberOfLetters; i++) {
        string letter = text.substr(i*singleLetterLength, singleLetterLength);
        textLetters.push_back(letter);
    }
    return textLetters;
}
