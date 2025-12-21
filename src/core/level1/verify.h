#ifndef VERIFY_H
#define VERIFY_H

#include <bits/stdc++.h>
#include "tokenizer.h"
using namespace std;

struct XMLError {
    string message;
    int line;
};

class XMLChecker {
private:
    vector<Token> tokens;
    string originalContent;

    vector<XMLError> errors;
    string fixedContent;

public:
    XMLChecker(const vector<Token> &tokens, const string &originalContent);

    // Run verification, fill errors vector. Returns true if valid.
    bool verify();

    // Return vector of errors
    vector<XMLError> getErrors() const;

    // Print errors to console
    void printErrors() const;

    // Get the fixed XML text (call fix() first)
    string getFixedContent() const;

    // Accessor for fix() function (declared in fix.h)
    friend class XMLFixer;
};

#endif // VERIFY_H