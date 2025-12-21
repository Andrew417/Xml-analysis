#include <bits/stdc++.h>
#include "level1/xml_reader.h"
#include "level1/minify.h"
#include "level1/compression.h"
#include "../test/test_compression.h"
#include <filesystem>
#include "../test/test_tree.cpp"
#include <vector>

using namespace std;

int main()
{

    // reading the file
    string inputFile = readXmlFile("resources/data/input_sample.xml");
    // cout << inputFile << endl;

    string outputFile = "resources/data/Minified_output.xml";
    string minfied_file = minifyXMLFile("resources/data/input_sample.xml", outputFile);
    // cout << "Minified XML saved to: " << minfied_file << endl;
    string inputFile = readXmlFile("resources/data/input_sample.xml");
    // cout << inputFile << endl;

    string minifiedFile = readXmlFile("resources/data/minified.xml");
    // cout << minifiedFile << endl;

    cout << "Before Compression: size = " << inputFile.length() << endl;

    // character to replace the most frequent pair , should be non used in the file
    unsigned char c = 128;

    // testing compression
    CompressionTest test1(minifiedFile, c);
    // === Test Minifier ===

    // ===============================================

    // ifstream file("test/TokenizerTest/Samples/xml_sample_2.xml");
    // stringstream buffer;

    // buffer << file.rdbuf(); // read whole file
    // string inputFile = buffer.str();

    // === Tokenizer Test ===

    // Tokenizer *sample1 = new Tokenizer(inputFile);
    // vector<Token> tokens = sample1->getOutputVector();

    // for (Token t : tokens)
    //     t.print();

    //====== Test Tree ============
    Tokenizer tokenizer(inputFile);
    vector<Token> tokens = tokenizer.getOutputVector();

    // Optional: print tokens for debugging
    // cout << "---- Tokens ----" << endl;
    // tokenizer.print();
    // cout << endl;

    Parser *parser = new Parser(tokens); // 3) Parse into tree
    NodeClass *root = parser->parse();

    cout << "---- DFS Tree ----" << endl;
    dfsPrint(root);           // 4) DFS Print the tree
    parser->deleteTree(root); // 5) Cleanup

    return 0;
}