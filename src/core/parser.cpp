#include <bits/stdc++.h>
#include "parser.h"

using namespace std;

// NodeClass implementations
NodeClass::NodeClass(string tag)
{
    this->tag = tag;
    text = "";
}

void NodeClass::addAttribute(string name, string value)
{
    attributes.push_back({name, value}); // for attributes (if exist)
}

void NodeClass::addChild(NodeClass *child)
{
    children.push_back(child);
}

void NodeClass::appendText(string t)
{
    text = text + t;
}

string NodeClass::getTag()
{
    return tag;
}

vector<pair<string, string>> NodeClass::getAttributes()
{
    return attributes; // for attributes (if exist)
}

vector<NodeClass *> NodeClass::getChildren()
{
    return children;
}

string NodeClass::getText()
{
    return text;
}

void NodeClass::print(int indent)
{
    for (int i = 0; i < indent; i++)
    {
        cout << "  "; // printing spaces for indentation
    }

    cout << "<" << tag; // tag opening

    for (auto &attr : attributes) // for attributes (if exist)
    {
        cout << " " << attr.first << "=\"" << attr.second << "\""; // printing each attribute(name="value")
    }

    cout << ">" << endl; // close the tag opening

    if (!text.empty()) // if text isnot empty
    {
        for (int i = 0; i < indent + 1; i++)
        {
            cout << "  "; // Indents the text line
        }
        cout << text << endl;
    }

    for (auto child : children) // Loops through child nodes
    {
        child->print(indent + 1);
    }

    for (int i = 0; i < indent; i++)
    {
        cout << "  "; // indents for closing tag
    }

    cout << "</" << tag << ">" << endl;
}

// parser implementations
Parser::Parser(vector<Token> tokens)
{
    this->tokens = tokens;
    currentPosition = 0;
    root = nullptr; // ADD THIS
}

void Parser::deleteTree(NodeClass *node)
{
    if (!node)
    {
        return;
    }

    for (auto child : node->getChildren())
    {
        deleteTree(child); // recursively deletes each child.
    }
    delete node;
}

Token Parser::getCurrentToken()
{
    if (currentPosition < tokens.size())
    {
        return tokens[currentPosition]; // return token at crnt pos
    }

    return Token(EndOfFile, "", 0);
}

void Parser::advance()
{
    currentPosition++;
}

void Parser::expect(TokenType type)
{
    if (getCurrentToken().getType() != type)
    {
        cout << "parse error (Expected) " << type << ", but got " << getCurrentToken().getType() << endl;
    }
}

NodeClass *Parser::parseElement()
{
    expect(TagName); // ensures that current token is a tag Name
    NodeClass *node = new NodeClass(getCurrentToken().getValue());
    advance();

    // for parsing attributes(if exist)
    while (getCurrentToken().getType() == AttributeName)
    {
        string name = getCurrentToken().getValue();
        advance();
        expect(AttributeValue);
        string value = getCurrentToken().getValue();
        node->addAttribute(name, value);
        advance();
    }

    // for parsing the content(children or text)
    while (!(getCurrentToken().getType() == TagClose && getCurrentToken().getValue() == node->getTag()))
    {
        if (getCurrentToken().getType() == TagName)
        {
            NodeClass *child = parseElement();
            node->addChild(child);
        }
        else if (getCurrentToken().getType() == Text)
        {
            node->appendText(getCurrentToken().getValue());
            advance();
        }
        else
        {
            cout << "parse error (Unexpected token) " << getCurrentToken().getType() << endl;
            advance();
        }
    }

    expect(TagClose);
    if (getCurrentToken().getValue() != node->getTag())
    {
        cout << "parse error (Unexpected token) " << node->getTag() << "> but got </" << getCurrentToken().getValue() << ">" << endl;
    }
    advance();

    return node;
}

NodeClass *Parser::parse()
{
    if (root)
    {
        return root;
    }

    // Skip StartOfFile token if present
    if (getCurrentToken().getType() == StartOfFile)
    {
        advance();
    }

    root = parseElement();
    expect(EndOfFile);
    return root;
}