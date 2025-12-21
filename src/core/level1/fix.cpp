#include "fix.h"
#include "verify.h"
#include <iostream>
#include "format.h"

using namespace std;

/***************************************
 * FIX PHASE
 **************************************/
// Helper to pretty-format XML using XmlFormatter
static string formatXml(const string &xml)
{
    if (xml.empty())
        return xml;
    return XmlFormatter::formatXmlString(xml, 4);
}

void XMLFixer::fix(XMLChecker &checker)
{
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
            // Helper: find index of name in stack
            auto findInStack = [&](const string &name) -> int
            {
                for (int k = (int)stack.size() - 1; k >= 0; --k)
                    if (stack[k] == name)
                        return k;
                return -1;
            };

            // If opening followers and it's not directly under a user, close up to user
            if (tag == "followers")
            {
                int idx = findInStack("user");
                if (idx != -1 && idx != (int)stack.size() - 1)
                {
                    while (!stack.empty() && stack.back() != "user")
                    {
                        checker.fixedContent += "</" + stack.back() + ">";
                        stack.pop_back();
                    }
                }
            }

            // If opening a post but no posts container exists, create one under the user
            if (tag == "post")
            {
                int idx = findInStack("posts");
                if (idx == -1)
                {
                    if (!stack.empty() && stack.back() == "user")
                    {
                        checker.fixedContent += "<posts>";
                        stack.push_back("posts");
                    }
                }
                else if (idx != (int)stack.size() - 1)
                {
                    while (!stack.empty() && stack.back() != "posts")
                    {
                        checker.fixedContent += "</" + stack.back() + ">";
                        stack.pop_back();
                    }
                }
            }

            // If we encounter a body or topics tag directly under <posts>,
            // ensure there is a <post> wrapper opened.
            if ((tag == "body" || tag == "topics") && !stack.empty() && stack.back() == "posts")
            {
                checker.fixedContent += "<post>";
                stack.push_back("post");
            }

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
                // close the expected tag first
                checker.fixedContent += "</" + expected + ">";
                stack.pop_back();

                // if after popping the expected tag the next on stack matches closing,
                // emit that closing as well (handles missing wrapper cases)
                if (!stack.empty() && stack.back() == closing)
                {
                    checker.fixedContent += "</" + closing + ">";
                    stack.pop_back();
                }
                // otherwise skip emitting this unexpected closing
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
            // orphan attributes outside tags — ignore
            continue;
        }
    }

    // close remaining open tags
    while (!stack.empty())
    {
        checker.fixedContent += "</" + stack.back() + ">";
        stack.pop_back();
    }
    // Format the fixed content for readability
    checker.fixedContent = formatXml(checker.fixedContent);
}