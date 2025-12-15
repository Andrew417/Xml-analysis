#include <bits/stdc++.h>
#include "../src/core/parser.h"

using namespace std;

// Helper function to print the tree using DFS
void dfsPrint(NodeClass *node, int indent = 0)
{
    if (!node)
        return;

    // Print indentation
    for (int i = 0; i < indent; i++)
    {
        cout << "  ";
    }

    // Print tag and attributes
    cout << "<" << node->getTag();
    /*for (auto &attr : node->getAttributes())
    {
        cout << " " << attr.first << "=\"" << attr.second << "\"";
    }*/
    cout << ">";

    // Print text if exists
    if (!node->getText().empty())
    {
        cout << " " << node->getText();
    }
    cout << endl;

    // Recursively print children
    for (auto child : node->getChildren())
    {
        dfsPrint(child, indent + 1);
    }

    // Print closing tag
    for (int i = 0; i < indent; i++)
    {
        cout << "  ";
    }
    cout << "</" << node->getTag() << ">" << endl;
}

// ============== Test Functions ==============

// Test 1: Simple XML
bool testSimpleXML()
{
    cout << "=== Test 1: Simple XML ===" << endl;

    string xmlInput = "<root><child>Hello World</child></root>";

    Tokenizer tokenizer(xmlInput);
    vector<Token> tokens = tokenizer.getOutputVector();

    Parser parser(tokens);
    NodeClass *root = parser.parse();

    bool passed = false;
    if (root)
    {
        passed = (root->getTag() == "root");

        vector<NodeClass *> children = root->getChildren();
        if (!children.empty())
        {
            passed = passed && (children[0]->getTag() == "child");
            passed = passed && (children[0]->getText() == "Hello World");
        }
        else
        {
            passed = false;
        }

        cout << "Parsed Tree:" << endl;
        dfsPrint(root);
    }

    parser.deleteTree(root);

    cout << "Result: " << (passed ? "PASSED" : "FAILED") << endl;
    cout << endl;
    return passed;
}

// // Test 2: XML with Attributes
// bool testXMLWithAttributes()
// {
//     cout << "=== Test 2: XML with Attributes ===" << endl;

//     string xmlInput = "<user id=\"123\" name=\"John\"><email>john@example.com</email></user>";

//     Tokenizer tokenizer(xmlInput);
//     vector<Token> tokens = tokenizer.getOutputVector();

//     Parser parser(tokens);
//     NodeClass *root = parser.parse();

//     bool passed = false;
//     if (root)
//     {
//         passed = (root->getTag() == "user");

//         vector<pair<string, string>> attrs = root->getAttributes();
//         bool hasId = false, hasName = false;
//         for (auto &attr : attrs)
//         {
//             if (attr.first == "id" && attr.second == "123")
//                 hasId = true;
//             if (attr.first == "name" && attr.second == "John")
//                 hasName = true;
//         }
//         passed = passed && hasId && hasName;

//         cout << "Parsed Tree:" << endl;
//         dfsPrint(root);
//     }

//     parser.deleteTree(root);

//     cout << "Result: " << (passed ? "PASSED" : "FAILED") << endl;
//     cout << endl;
//     return passed;
// }

// Test 3: Nested XML
bool testNestedXML()
{
    cout << "=== Test 3: Nested XML ===" << endl;

    string xmlInput = "<library><book><title>C++ Programming</title><author>Bjarne</author></book></library>";

    Tokenizer tokenizer(xmlInput);
    vector<Token> tokens = tokenizer.getOutputVector();

    Parser parser(tokens);
    NodeClass *root = parser.parse();

    bool passed = false;
    if (root)
    {
        passed = (root->getTag() == "library");

        vector<NodeClass *> children = root->getChildren();
        if (!children.empty() && children[0]->getTag() == "book")
        {
            vector<NodeClass *> bookChildren = children[0]->getChildren();
            passed = passed && (bookChildren.size() == 2);
        }

        cout << "Parsed Tree:" << endl;
        dfsPrint(root);
    }

    parser.deleteTree(root);

    cout << "Result: " << (passed ? "PASSED" : "FAILED") << endl;
    cout << endl;
    return passed;
}

// Test 4: Multiple Siblings
bool testMultipleSiblings()
{
    cout << "=== Test 4: Multiple Siblings ===" << endl;

    string xmlInput = "<root><a>First</a><b>Second</b><c>Third</c></root>";

    Tokenizer tokenizer(xmlInput);
    vector<Token> tokens = tokenizer.getOutputVector();

    Parser parser(tokens);
    NodeClass *root = parser.parse();

    bool passed = false;
    if (root)
    {
        vector<NodeClass *> children = root->getChildren();
        passed = (children.size() == 3);

        if (passed)
        {
            passed = passed && (children[0]->getTag() == "a");
            passed = passed && (children[1]->getTag() == "b");
            passed = passed && (children[2]->getTag() == "c");
            passed = passed && (children[0]->getText() == "First");
            passed = passed && (children[1]->getText() == "Second");
            passed = passed && (children[2]->getText() == "Third");
        }

        cout << "Parsed Tree:" << endl;
        dfsPrint(root);
    }

    parser.deleteTree(root);

    cout << "Result: " << (passed ? "PASSED" : "FAILED") << endl;
    cout << endl;
    return passed;
}

// Test 5: Empty Element
bool testEmptyElement()
{
    cout << "=== Test 5: Empty Element ===" << endl;

    string xmlInput = "<empty></empty>";

    Tokenizer tokenizer(xmlInput);
    vector<Token> tokens = tokenizer.getOutputVector();

    Parser parser(tokens);
    NodeClass *root = parser.parse();

    bool passed = false;
    if (root)
    {
        passed = (root->getTag() == "empty");
        passed = passed && (root->getChildren().empty());
        passed = passed && (root->getText().empty());

        cout << "Parsed Tree:" << endl;
        dfsPrint(root);
    }

    parser.deleteTree(root);

    cout << "Result: " << (passed ? "PASSED" : "FAILED") << endl;
    cout << endl;
    return passed;
}

// Test 6: From File
bool testFromFile(const string &filename)
{
    cout << "=== Test 6: From File ===" << endl;

    ifstream file(filename);
    if (!file.is_open())
    {
        cerr << "Error: Could not open file " << filename << endl;
        cout << "Result: SKIPPED" << endl;
        cout << endl;
        return false;
    }

    stringstream buffer;
    buffer << file.rdbuf();
    string xmlInput = buffer.str();
    file.close();

    Tokenizer tokenizer(xmlInput);
    vector<Token> tokens = tokenizer.getOutputVector();

    Parser parser(tokens);
    NodeClass *root = parser.parse();

    bool passed = (root != nullptr);

    if (root)
    {
        cout << "Parsed Tree:" << endl;
        dfsPrint(root);
    }

    parser.deleteTree(root);

    cout << "Result: " << (passed ? "PASSED" : "FAILED") << endl;
    cout << endl;
    return passed;
}

// Run all tests and return summary
void runAllParserTests()
{
    cout << "========================================" << endl;
    cout << "       PARSER TEST SUITE" << endl;
    cout << "========================================" << endl;
    cout << endl;

    int totalTests = 0;
    int passedTests = 0;

    // Run tests
    if (testSimpleXML())
        passedTests++;
    totalTests++;

    if (testNestedXML())
        passedTests++;
    totalTests++;

    if (testMultipleSiblings())
        passedTests++;
    totalTests++;

    if (testEmptyElement())
        passedTests++;
    totalTests++;

    // Uncomment to test from file
    // if (testFromFile("resources/data/input_sample.xml")) passedTests++;
    // totalTests++;

    // Print summary
    cout << "========================================" << endl;
    cout << "       TEST SUMMARY" << endl;
    cout << "========================================" << endl;
    cout << "Passed: " << passedTests << "/" << totalTests << endl;

    if (passedTests == totalTests)
    {
        cout << "All tests PASSED!" << endl;
    }
    else
    {
        cout << "Some tests FAILED!" << endl;
    }
    cout << "========================================" << endl;
}