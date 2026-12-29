#pragma once
#include "Reflector.h"
#include "Rotor.h"
#include <vector>
#include <string>
#include <map>

class Enigma {
    public:
        Enigma();
        void setAlphabet(vector<string> alphabet);
        void addRotor(Rotor rotor);
        void addReflector(Reflector reflector);
        std::string encodeText(std::string text);
        void setupRotor(int index, string initialPosition);
        void setupReflector(int index);
        void reset();

    private:
        std::string encodeCharacter(std::string character); //główna implementacja algorytmu
        void moveRotors();
		vector<std::string> splitText(std::string text);

        vector<Rotor> rotors;
        vector<Reflector> reflectors;

        vector<Rotor> configuredRotors;
        int configuredReflector;
        vector<string> alphabet;
        map<string, int> lettersIndices;
};
