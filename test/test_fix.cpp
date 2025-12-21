#include <iostream>
#include <string>
#include <vector>
#include "tokenizer.h"
#include "verify.h"
#include "fix.h"

using namespace std;

// Function to run a single fix test
void runFixTest(const string& testName, const string& xml, 
                const string& expectedFixed, int expectedFixes = 0) {
    cout << "\n" << string(60, '=') << endl;
    cout << "TEST: " << testName << endl;
    cout << string(60, '-') << endl;
    
    cout << "Original XML: " << (xml.length() > 60 ? xml.substr(0, 57) + "..." : xml) << endl;
    
    // Tokenize the input
    vector<Token> tokens = tokenizeString(xml);
    
    // Create XMLChecker
    XMLChecker checker(tokens, xml);
    
    // First verify to see errors
    cout << "\n--- Verification Results ---" << endl;
    bool isValid = checker.verify();
    
    // Apply fixes
    cout << "\n--- Applying Fixes ---" << endl;
    XMLFixer::fix(checker);
    string fixedXML = checker.getFixedContent();
    
    cout << "\nFixed XML: " << (fixedXML.length() > 60 ? fixedXML.substr(0, 57) + "..." : fixedXML) << endl;
    
    // Verify the fixed XML
    vector<Token> fixedTokens = tokenizeString(fixedXML);
    XMLChecker fixedChecker(fixedTokens, fixedXML);
    bool fixedIsValid = fixedChecker.verify();
    
    
    // Check if fixed matches expected
    cout << "\n=== Test Results ===" << endl;
    cout << "Expected fixed: " << expectedFixed << endl;
    cout << "Actual fixed:   " << fixedXML << endl;
    
    if (fixedXML == expectedFixed) {
        cout << " Fixed XML matches expected" << endl;
    } else {
        cout << " Fixed XML does NOT match expected" << endl;

    }
    
    if (fixedIsValid) {
        cout << " Fixed XML is valid" << endl;
    } else {
        cout << " Fixed XML is not valid" << endl;
    }
    
    cout << string(60, '=') << endl;
}

// Test basic fix scenarios
void testBasicFixes() {
    cout << "\n" << string(70, '=') << endl;
    cout << "BASIC FIX TESTS" << endl;
    cout << string(70, '=') << endl;
    
    // Test 1: Missing closing tag
    runFixTest("Missing Closing Tag", 
               "<root><child>text</root>",
               "<root><child>text</child></root>");
    
    // Test 2: Mismatched tags
    runFixTest("Mismatched Tags", 
               "<root><child>text</wrong></root>",
               "<root><child>text</child></root>");
    
    // Test 3: Unexpected closing tag
    runFixTest("Unexpected Closing Tag", 
               "</root><child>text</child>",
               "<child>text</child>");
    
    // Test 4: Multiple missing tags
    runFixTest("Multiple Missing Tags", 
               "<a><b><c>text</a>",
               "<a><b><c>text</c></b></a>");
}

// Test nested structures
void testNestedFixes() {
    cout << "\n" << string(70, '=') << endl;
    cout << "NESTED STRUCTURE FIX TESTS" << endl;
    cout << string(70, '=') << endl;
    
    // Test 1: Deep nesting with error
    runFixTest("Deep Nesting with Error", 
               "<a><b><c><d><e>text</e></d></b></a>",
               "<a><b><c><d><e>text</e></d></c></b></a>");
    
    // Test 2: Complex error scenario
    runFixTest("Complex Error Scenario", 
               "<a><b><c>text</b></d></a>",
               "<a><b><c>text</c></b></a>");
    
    // Test 3: Multiple consecutive errors
    runFixTest("Multiple Consecutive Errors", 
               "<a><b></c></a><d></e>",
               "<a><b></b></a><d></d>");
}

// Test edge cases
void testEdgeCaseFixes() {
    cout << "\n" << string(70, '=') << endl;
    cout << "EDGE CASE FIX TESTS" << endl;
    cout << string(70, '=') << endl;
    
    // Test 1: Empty XML
    runFixTest("Empty XML", "", "");
    
    // Test 2: Only text
    runFixTest("Only Text", "Just some text", "Just some text");
    
    // Test 3: Only opening tag
    runFixTest("Only Opening Tag", "<root>", "<root></root>");
    
    // Test 4: Only closing tags
    runFixTest("Only Closing Tags", "</root></child>", "");
    
}

// Test HTML-like structures
void testHTMLLikeFixes() {
    cout << "\n" << string(70, '=') << endl;
    cout << "HTML-LIKE STRUCTURE FIX TESTS" << endl;
    cout << string(70, '=') << endl;
    
    // Test 1: Broken HTML
    runFixTest("Broken HTML", 
               "<html><head><title>Test</title></head><body><p>Hello</body></html>",
               "<html><head><title>Test</title></head><body><p>Hello</p></body></html>");
    
    // Test 2: Complex HTML with error
    string brokenHTML = "<div><h1>Title</h1><p>Paragraph with<b>bold</div>";
    string fixedHTML = "<div><h1>Title</h1><p>Paragraph with<b>bold</b></p></div>";
    runFixTest("Complex Broken HTML", brokenHTML, fixedHTML);
}

// Test that valid XML is not modified
void testValidXMLNotModified() {
    cout << "\n" << string(70, '=') << endl;
    cout << "VALID XML SHOULD NOT BE MODIFIED TESTS" << endl;
    cout << string(70, '=') << endl;
    
    // Test 1: Simple valid XML
    runFixTest("Simple Valid XML", 
               "<root><child>text</child></root>",
               "<root><child>text</child></root>");
    
    // Test 2: Valid with attributes
    runFixTest("Valid with Attributes", 
               "<book id=\"123\">Title</book>",
               "<book id=\"123\">Title</book>");
    
    // Test 3: Deeply nested valid XML
    runFixTest("Deeply Nested Valid", 
               "<a><b><c><d><e>text</e></d></c></b></a>",
               "<a><b><c><d><e>text</e></d></c></b></a>");
}

// Interactive test mode
void interactiveFixTest() {
    cout << "\n" << string(70, '=') << endl;
    cout << "INTERACTIVE FIX TEST MODE" << endl;
    cout << string(70, '=') << endl;
    
    cout << "Enter broken XML to fix (press Enter twice to finish):" << endl;
    
    string xml;
    string line;
    while (getline(cin, line)) {
        if (line.empty()) {
            break;
        }
        xml += line + "\n";
    }
    
    if (!xml.empty()) {
        cout << "\n--- Testing your XML ---" << endl;
        vector<Token> tokens = tokenizeString(xml);
        XMLChecker checker(tokens, xml);
        
        cout << "\n--- Verification ---" << endl;
        bool isValid = checker.verify();
        
        if (!isValid) {
            cout << "\n--- Applying Fixes ---" << endl;
            XMLFixer::fix(checker);
            
            cout << "\n=== Results ===" << endl;
            cout << "Original XML had " << checker.getErrors().size() << " error(s)" << endl;
            cout << "\nFixed XML:" << endl;
            cout << checker.getFixedContent() << endl;
            
            // Verify the fix
            vector<Token> fixedTokens = tokenizeString(checker.getFixedContent());
            XMLChecker fixedChecker(fixedTokens, checker.getFixedContent());
            bool fixedIsValid = fixedChecker.verify();
            
            cout << "\nFixed XML is " << (fixedIsValid ? "✅ VALID" : "❌ INVALID") << endl;
        } else {
            cout << "\nXML is already valid. No fixes needed." << endl;
        }
    } else {
        cout << "No XML provided." << endl;
    }
}

// Main function
/*int main() {
    cout << string(70, '=') << endl;
    cout << "XML FIXER TEST SUITE" << endl;
    cout << "Testing fix() functionality" << endl;
    cout << string(70, '=') << endl;
    
    // Run all test suites
    testBasicFixes();
    testNestedFixes();
    testEdgeCaseFixes();
    testHTMLLikeFixes();
    testValidXMLNotModified();
    
    // Uncomment to enable interactive testing
    // interactiveFixTest();
    
    cout << "\n" << string(70, '=') << endl;
    cout << "ALL FIX TESTS COMPLETED" << endl;
    cout << string(70, '=') << endl;
    
    return 0;
}*/