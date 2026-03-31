#include "parser.h"
#include <sstream>

vector<string> split(const string &input){
    stringstream ss(input);
    string word;
    vector<string> tokens;
    while(ss >> word) tokens.push_back(word);
    return tokens;
}