#include <bits/stdc++.h>
#include "level1/xml_reader.h"
#include "level1/minify.h"
#include "../src/core/tokenizer.h"
using namespace std;

int main()
{
    // === Test Minifier ===
    /*
    // reading the file
    string inputFile = readXmlFile();
    // cout << inputFile << endl;

    string outputFile = "resources/data/Minified_output.xml";
    string minfied_file = minifyXMLFile("resources/data/input_sample.xml", outputFile);
    cout << "Minified XML saved to: " << minfied_file << endl;
*/
// ===============================================

    ifstream file("test/TokenizerTest/Samples/xml_sample_1.xml");
    stringstream buffer;

    buffer << file.rdbuf();   // read whole file
    string inputFile = buffer.str();


    // === Tokenizer Test ===
    Tokenizer *tokenizerTest = new Tokenizer(inputFile);

    vector<TokenClass> tokens1 = tokenizerTest->tokenize();

    for(TokenClass t : tokens1)
        t.print();

    return 0;
}