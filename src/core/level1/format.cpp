// Formatter.cpp
// Core formatting logic only - no file operations
// This file just makes XML trees pretty

#include "Formatter.h"
#include "parser.h"
#include "tokenizer.h"
#include <sstream>
#include <iostream>
#include <algorithm>
#include <cctype>
using namespace std;

// Helper: Parse XML string into tree
static NodeClass *parseXmlString(const string &xmlString)
{
    Tokenizer tokenizer(xmlString);
    vector<Token> tokens = tokenizer.getOutputVector();
    Parser parser(tokens);
    return parser.parse();
}

// Helper: Clean up tree memory
static void deleteTree(NodeClass *node)
{
    if (!node)
        return;
    vector<NodeClass *> children = node->getChildren();
    for (NodeClass *child : children)
    {
        deleteTree(child);
    }
    delete node;
}

// Format tree into pretty XML string
string XmlFormatter::formatTree(NodeClass *rootNode, int indentSize)
{
    if (!rootNode)
    {
        return "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n<!-- Empty XML -->";
    }

    string result = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    formatNode(rootNode, result, 0, indentSize);
    return result;
}

// Format XML string directly
string XmlFormatter::formatXmlString(const string &xmlString, int indentSize)
{
    NodeClass *rootNode = parseXmlString(xmlString);

    if (!rootNode)
    {
        return "Error: Can't parse this XML string";
    }

    string result = formatTree(rootNode, indentSize);
    deleteTree(rootNode);
    return result;
}

// Format one node (recursive)
void XmlFormatter::formatNode(NodeClass *node,
                              string &result,
                              int currentIndent,
                              int indentSize)
{

    if (!node)
        return;

    string indent = createIndent(currentIndent, indentSize);
    string tagName = node->getTag();

    // Add opening tag
    result += indent + "<" + tagName;

    // Add attributes if any
    auto attributes = node->getAttributes();
    if (!attributes.empty())
    {
        result += " " + formatAttributes(attributes);
    }

    // Check content
    string nodeText = node->getText();
    vector<NodeClass *> children = node->getChildren();
    bool hasText = !nodeText.empty();
    bool hasChildren = !children.empty();

    // Empty tag
    if (!hasText && !hasChildren)
    {
        result += "/>\n";
        return;
    }

    result += ">";

    // Tag with only text
    if (hasText && !hasChildren)
    {
        result += escapeXmlContent(nodeText) + "</" + tagName + ">\n";
        return;
    }

    // Tag with children
    if (hasText)
    {
        result += escapeXmlContent(nodeText);
    }

    if (hasChildren)
    {
        result += "\n";
        for (NodeClass *child : children)
        {
            formatNode(child, result, currentIndent + 1, indentSize);
        }
        result += indent + "</" + tagName + ">\n";
    }
    else
    {
        result += "\n";
    }
}

// Format attributes
string XmlFormatter::formatAttributes(const vector<pair<string, string>> &attributes)
{
    if (attributes.empty())
        return "";

    string result;
    for (const auto &attr : attributes)
    {
        result += attr.first + "=\"" + escapeXmlContent(attr.second) + "\" ";
    }

    if (!result.empty())
        result.pop_back(); // Remove last space
    return result;
}

// Escape special XML characters
string XmlFormatter::escapeXmlContent(const string &content)
{
    string escaped;

    for (char c : content)
    {
        switch (c)
        {
        case '&':
            escaped += "&amp;";
            break;
        case '<':
            escaped += "&lt;";
            break;
        case '>':
            escaped += "&gt;";
            break;
        case '\"':
            escaped += "&quot;";
            break;
        case '\'':
            escaped += "&apos;";
            break;
        default:
            escaped += c;
            break;
        }
    }
    return escaped;
}

// Create indentation
string XmlFormatter::createIndent(int level, int indentSize)
{
    if (level <= 0)
        return "";
    return string(level * indentSize, ' ');
}
