#ifndef PARSER_H 
#define PARSER_H

#include <iostream>
#include <vector>
#include <string>
#include "tokenizer.h"

using namespace std;

struct Node
{
    string tag;
    vector<Node*> children;
    string text;
};



class NodeClass
{
private:
    string tag;
    vector<NodeClass*> children;
    string text;

public:
    NodeClass(string tag);
    void addChild(NodeClass* child);
    void appendText(string t);  //appending text content to the node
    string getTag();
    vector<NodeClass*> getChildren();
    string getText();
    void print(int indent = 0);
};




class Parser
{
private:
    vector<Token> tokens;  // storing tokens from tokenizer
    int currentPosition = 0;
    NodeClass * root = nullptr;

public:
    Parser(vector<Token> tokens);
    NodeClass * parse();  // parsing fn return root
    Token getCurrentToken();
    void advance();  
    void expect(TokenType type);  // check if current token matches expected type(error if not)
    NodeClass * parseElement();  // parsing single xml element
    void deleteTree(NodeClass * node);
};

#endif