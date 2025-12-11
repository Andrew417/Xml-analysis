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
    string outputFile = "resources/data/Minified_output.xml";
    string minfied_file = minifyXMLFile("resources/data/input_sample.xml", outputFile);
    // cout << "Minified XML saved to: " << minfied_file << endl;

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
    checker.printErrors();    
    // ======================================

    /*cout << string(70, '=') << endl;
    cout << "XML VERIFIER TEST SUITE" << endl;
    cout << "Comprehensive testing of verify() functionality" << endl;
    cout << string(70, '=') << endl;
    
    // Run the comprehensive test suite
    runComprehensiveTestSuite();
    
    // Run specific functionality tests
    testSpecificFunctionality();
    
    cout << "\n" << string(70, '=') << endl;
    cout << "ALL TESTS COMPLETED" << endl;
    cout << string(70, '=') << endl;*/
    

    

    return 0;
}