#include "verify.h"
#include <stack>
#include <iostream>

XMLChecker::XMLChecker(const vector<Token> &tokens, const string &originalContent)
    : tokens(tokens), originalContent(originalContent)
{
}

/***************************************
 * VERIFICATION PHASE
 **************************************/

// verify: checks tokens for mismatched / missing / unexpected tags
bool XMLChecker::verify()
{
    errors.clear();
    stack<pair<string, int>> st; // <tagName, lineNumber>

    for (size_t i = 0; i < tokens.size(); ++i)
    {
        TokenType t = tokens[i].getType();

        if (t == StartOfFile || t == EndOfFile)
            continue;

        if (t == TagName) // opening tag
        {
            st.push({tokens[i].getValue(), tokens[i].getLineNumber()});
        }
        else if (t == TagClose) // closing tag: </name>
        {
            string closing = tokens[i].getValue();
            int line = tokens[i].getLineNumber();

            if (st.empty())
            {
                errors.push_back({"Unexpected closing tag </" + closing + ">", line});
            }
            else
            {
                string expected = st.top().first;

                if (expected != closing)
                {
                    errors.push_back({"Mismatched tag. Expected </" + expected + "> but found </" + closing + ">",
                                      line});

                    st.pop(); // pretend corrected
                }
                else
                {
                    st.pop(); // matched normally
                }
            }
        }
    }

    // Stack contains missing closing tags
    while (!st.empty())
    {
        auto top = st.top();
        st.pop();

        errors.push_back({"Missing closing tag </" + top.first + ">",
                          top.second});
    }

    printErrors();

    return errors.empty();
}

vector<XMLError> XMLChecker::getErrors() const
{
    return errors;
}

void XMLChecker::printErrors() const
{
    if (errors.empty())
    {
        cout << "XML is valid.\n";
        return;
    }

    cout << "ERROR: " << errors.size() << " issues detected.\n";
    for (auto &e : errors)
    {
        if (e.line > 0)
            cout << "Line " << e.line << ": " << e.message << "\n";
        else
            cout << e.message << "\n";
    }
}

string XMLChecker::getFixedContent() const
{
    return fixedContent;
}