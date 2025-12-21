#include <bits/stdc++.h>
#include "level1/xml_reader.h"
#include "level1/minify.h"
#include "../level1/xml_to_json.h"
#include "../test/test_tree.cpp"
#include "verify.h"
#include "fix.h"
#include <vector>
#include "../test/test_verify.cpp"
#include "../test/test_fix.cpp"

using namespace std;

int main()
{
    string inputFile = readXmlFile("resources/data/input_sample.xml");
    string outputFile = "resources/data/Minified_output.xml";
    // string minfied_file = minifyXMLFile("resources/data/input_sample.xml", outputFile);
    // cout << "Minified XML saved to: " << minfied_file << endl;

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
    // dfsPrint(root); // 4) DFS Print the tree

    cout << "\n\n---- JSON Output ----\n";
    std::string jsonOutputFile = "resources/data/Output.json";

    xmlToJsonWrapper(inputFile, jsonOutputFile);

    // ===== ADD YOUR VERIFICATION HERE =====
    // This is non-intrusive - added at the end
    cout << "\n========================================" << endl;
    cout << "XML Verification Check" << endl;
    cout << "========================================" << endl;

    // Re-use the tokens already generated
    XMLChecker checker(tokens, inputFile);
    bool isValid = checker.verify();
    cout << checker.getFixedContent();
    // ======================================

    return 0;
}