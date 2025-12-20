#ifndef TEST_TREE_H
#define TEST_TREE_H

#include <bits/stdc++.h>
#include "../src/core/parser.h"
using namespace std;

class TestParser
{
private:
    // std::vector<TestResult> results;
    int totalTests = 0;
    int passedTests = 0;
    int failedTests = 0;

    void dfsPrint(NodeClass *node, int indent = 0);

public:
    void runAllParserTests();
    bool testFromFile(const string &filename);
    bool testEmptyElement();
    bool testMultipleSiblings();
    bool testNestedXML();
    bool testXMLWithAttributes();
    bool testSimpleXML();
};

#endif