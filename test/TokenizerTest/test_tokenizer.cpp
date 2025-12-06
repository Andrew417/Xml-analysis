#include <bits/stdc++.h>
#include "../src/core/tokenizer.h"
using namespace std;


int main(){

    ifstream file("test/TokenizerTest/Samples/xml_sample_1.xml");
    stringstream buffer;

    buffer << file.rdbuf();   // read whole file
    string inputFile = buffer.str();

    Tokenizer *tokenizerTest = new Tokenizer(inputFile);

    vector<Token> tokens1 = tokenizerTest->tokenize();

    for(Token t : tokens1)
        t.print();



}
