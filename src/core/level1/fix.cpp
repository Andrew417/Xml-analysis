#include "fix.h"
#include "verify.h"
#include <iostream>

using namespace std;

/***************************************
 * FIX PHASE
 **************************************/
void XMLFixer::fix(XMLChecker& checker)
{
    // First check if XML is already valid
    bool isValid = checker.errors.empty();
    if (isValid) {
        // If no errors, keep original content or reconstructed valid content
        checker.fixedContent = checker.originalContent;
        cout << "XML is already valid. No fixes applied." << endl;
        return;
    }
    
    checker.fixedContent.clear();
    vector<string> stack; // only tag names needed for reconstruction

    for (size_t i = 0; i < checker.tokens.size(); ++i)
    {
        TokenType t = checker.tokens[i].getType();

        if (t == StartOfFile || t == EndOfFile)
            continue;

        /************ OPENING TAG ************/
        if (t == TagName)
        {
            string tag = checker.tokens[i].getValue();
            stack.push_back(tag);

            // collect attributes
            vector<pair<string, string>> attrs;
            size_t j = i + 1;

            while (j < checker.tokens.size() &&
                   (checker.tokens[j].getType() == AttributeName ||
                    checker.tokens[j].getType() == AttributeValue))
            {
                if (checker.tokens[j].getType() == AttributeName)
                {
                    string name = checker.tokens[j].getValue();
                    string val = "";

                    if (j + 1 < checker.tokens.size() &&
                        checker.tokens[j + 1].getType() == AttributeValue)
                    {
                        val = checker.tokens[j + 1].getValue();
                        j += 2;
                    }
                    else
                        j++;

                    attrs.push_back({name, val});
                }
                else
                {
                    attrs.push_back({"", checker.tokens[j].getValue()});
                    j++;
                }
            }

            // skip attribute tokens
            if (j > i + 1)
                i = j - 1;

            // write opening tag
            checker.fixedContent += "<" + tag;

            for (auto &a : attrs)
            {
                if (a.first.empty())
                    checker.fixedContent += " " + a.second;
                else
                    checker.fixedContent += " " + a.first + "=\"" + a.second + "\"";
            }

            checker.fixedContent += ">";
        }

        /************ CLOSING TAG ************/
        else if (t == TagClose)
        {
            string closing = checker.tokens[i].getValue();

            if (stack.empty())
            {
                // unexpected → skip it
                continue;
            }

            string expected = stack.back();

            if (expected != closing)
            {
                // replace wrong closing tag
                checker.fixedContent += "</" + expected + ">";
                stack.pop_back();
            }
            else
            {
                checker.fixedContent += "</" + closing + ">";
                stack.pop_back();
            }
        }

        /************ TEXT NODE ************/
        else if (t == Text)
        {
            checker.fixedContent += checker.tokens[i].getValue();
        }

        /************ ORPHAN ATTRIBUTES ************/
        else if (t == AttributeName || t == AttributeValue)
        {
            // Skip orphan attributes - they shouldn't appear outside tags
            continue;
        }
    }

    // close remaining open tags
    while (!stack.empty())
    {
        checker.fixedContent += "</" + stack.back() + ">";
        stack.pop_back();
    }
}