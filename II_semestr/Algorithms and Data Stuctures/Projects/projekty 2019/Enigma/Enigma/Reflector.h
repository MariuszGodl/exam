#pragma once

#include "EnigmaElement.h"

class Reflector : public EnigmaElement {
public:
    Reflector(vector<string> permutation);
    string encode(string letter, map<string, int> &lettersIndices);

};
