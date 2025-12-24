#include <iostream>
#include <string>
#include <vector>
#include "tokenizer.h"
#include "verify.h"
#include "fix.h"

using namespace std;

// Helper function to tokenize a string
vector<Token> tokenizeString(const string& xml) {
    Tokenizer tokenizer(xml);
    return tokenizer.getOutputVector();
}

// Test case function
bool runVerificationTest(const string& testName, const string& xml, 
                         bool expectedValid, int expectedErrorCount = 0) {
    cout << "\n" << string(60, '=') << endl;
    cout << "TEST: " << testName << endl;
    cout << string(60, '-') << endl;
    cout << "XML Input: \"" << xml << "\"" << endl;
    
    vector<Token> tokens = tokenizeString(xml);
    XMLChecker checker(tokens, xml);
    bool isValid = checker.verify();
    vector<XMLError> errors = checker.getErrors();
    
    cout << "\nVerification Results:" << endl;
    cout << "  Expected: " << (expectedValid ? "VALID" : "INVALID") 
         << " with " << expectedErrorCount << " error(s)" << endl;
    cout << "  Actual:   " << (isValid ? "VALID" : "INVALID") 
         << " with " << errors.size() << " error(s)" << endl;
    
    if (!errors.empty()) {
        cout << "\nErrors found:" << endl;
        for (size_t i = 0; i < errors.size(); i++) {
            cout << "  " << (i+1) << ". Line " << errors[i].line 
                 << ": " << errors[i].message << endl;
        }
    }
    
    bool passed = (isValid == expectedValid) && 
                  (errors.size() == expectedErrorCount);
    
    if (passed) {
        cout << "\n✅ TEST PASSED" << endl;
    } else {
        cout << "\n❌ TEST FAILED" << endl;
    }
    
    return passed;
}

// Run comprehensive test suite
void runComprehensiveTestSuite() {
    cout << "\n" << string(70, '=') << endl;
    cout << "COMPREHENSIVE VERIFICATION TEST SUITE" << endl;
    cout << string(70, '=') << endl;
    
    int passedTests = 0;
    int totalTests = 0;
    
    // Basic tests
    cout << "\n--- BASIC TESTS ---" << endl;
    totalTests++; passedTests += runVerificationTest("Valid Simple XML", 
        "<root>text</root>", true, 0);
    
    totalTests++; passedTests += runVerificationTest("Valid Nested XML", 
        "<a><b><c>text</c></b></a>", true, 0);
    
    totalTests++; passedTests += runVerificationTest("Missing Closing Tag", 
        "<root><child>text</root>", false, 1);
    
    totalTests++; passedTests += runVerificationTest("Unexpected Closing Tag", 
        "</root>", false, 1);
    
    totalTests++; passedTests += runVerificationTest("Mismatched Tags", 
        "<root><child>text</wrong></root>", false, 1);
    
    // Advanced tests
    cout << "\n--- ADVANCED TESTS ---" << endl;
    totalTests++; passedTests += runVerificationTest("Multiple Missing Tags", 
        "<a><b><c>text</a>", false, 2);
    
    totalTests++; passedTests += runVerificationTest("Complex Error Scenario", 
        "<a><b><c>text</b></d></a>", false, 2);
    
    totalTests++; passedTests += runVerificationTest("Text Only Content", 
        "Just some text without tags", true, 0);
    
    totalTests++; passedTests += runVerificationTest("Empty String", 
        "", true, 0);
    
    totalTests++; passedTests += runVerificationTest("Only Whitespace", 
        "   \n\t  ", true, 0);
    
    // Edge cases
    cout << "\n--- EDGE CASES ---" << endl;
    totalTests++; passedTests += runVerificationTest("Single Opening Tag", 
        "<root>", false, 1);
    
    totalTests++; passedTests += runVerificationTest("Valid with Attributes", 
        "<root id=\"1\"><child>text</child></root>", true, 0);
    
    totalTests++; passedTests += runVerificationTest("Mixed Content", 
        "<root>text1<child>text2</child>text3</root>", true, 0);
    
    totalTests++; passedTests += runVerificationTest("Deep Nesting with Error", 
        "<a><b><c><d><e>text</e></d></b></a>", false, 2);
    
    totalTests++; passedTests += runVerificationTest("Multiple Consecutive Errors", 
        "<a><b></c></a><d></e>", false, 2);
    
    // Summary
    cout << "\n" << string(70, '=') << endl;
    cout << "TEST SUITE SUMMARY" << endl;
    cout << string(70, '-') << endl;
    cout << "Total Tests: " << totalTests << endl;
    cout << "Passed: " << passedTests << endl;
    cout << "Failed: " << (totalTests - passedTests) << endl;
    cout << "Success Rate: " << (passedTests * 100.0 / totalTests) << "%" << endl;
    cout << string(70, '=') << endl;
}

// Test specific functionality
void testSpecificFunctionality() {
    cout << "\n" << string(70, '=') << endl;
    cout << "SPECIFIC FUNCTIONALITY TESTS" << endl;
    cout << string(70, '=') << endl;
    
    // Test line numbers with multi-line XML
    cout << "\n1. Testing Line Numbers with Multi-line XML:" << endl;
    string multilineXML = 
        "<document>\n"
        "  <header>\n"
        "    <title>Test</title>\n"
        "  </header>\n"
        "  <body>\n"
        "    <p>Paragraph 1</wrong>\n"
        "  </body>\n"
        "</document>";
    
    vector<Token> tokens = tokenizeString(multilineXML);
    XMLChecker checker(tokens, multilineXML);
    checker.verify();
    
    cout << "XML (error on line 6):" << endl;
    cout << multilineXML << endl;
    cout << "\nVerification Errors:" << endl;
    checker.printErrors();
    
    // Test getErrors() method
    cout << "\n2. Testing getErrors() Method:" << endl;
    string errorXML = "<a><b></c></a>";
    tokens = tokenizeString(errorXML);
    XMLChecker checker2(tokens, errorXML);
    checker2.verify();
    
    vector<XMLError> errors = checker2.getErrors();
    cout << "XML: " << errorXML << endl;
    cout << "Number of errors retrieved: " << errors.size() << endl;
    cout << "Error messages:" << endl;
    for (const auto& error : errors) {
        cout << "  - Line " << error.line << ": " << error.message << endl;
    }
    
    // Test printErrors() with valid XML
    cout << "\n3. Testing printErrors() with Valid XML:" << endl;
    string validXML = "<root><child>text</child></root>";
    tokens = tokenizeString(validXML);
    XMLChecker checker3(tokens, validXML);
    checker3.verify();
    cout << "XML: " << validXML << endl;
    cout << "Output from printErrors(): ";
    checker3.printErrors();
}



/*int main() {
    cout << string(70, '=') << endl;
    cout << "XML VERIFIER TEST SUITE" << endl;
    cout << "Comprehensive testing of verify() functionality" << endl;
    cout << string(70, '=') << endl;
    
    // Run the comprehensive test suite
    runComprehensiveTestSuite();
    
    // Run specific functionality tests
    testSpecificFunctionality();
    
    cout << "\n" << string(70, '=') << endl;
    cout << "ALL TESTS COMPLETED" << endl;
    cout << string(70, '=') << endl;
    
    return 0;
}*/