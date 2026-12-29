#pragma once

#include <string>
#include <vector>
#include <iostream>
#include <map>
using namespace std;

class EnigmaElement {
    public:
        EnigmaElement(vector<string> permutations);
        virtual string encode(string letter, map<string, int>& lettersIndices) = 0;

    protected:
        vector<string> permutations;

};
