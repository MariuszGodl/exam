#pragma once

#include "EnigmaElement.h"

class Rotor : public EnigmaElement {
private:
    int rotorPosition;
    bool shouldMove;
    vector<string> turnoverLetters;
    string encode_move_left(string letter, map<string, int>& lettersIndices);
    string encode_move_right(string letter, map<string, int>& lettersIndices);
public:
    Rotor(vector<string> permutation, vector<string> turnoverLetters);
    void setInitialPosition(std::string letter);
    void moveIfNeeded();
	void move();
    bool isTurnoverLetter(string letter);
    string encode(string letter, map<string, int> &lettersIndices);
};
