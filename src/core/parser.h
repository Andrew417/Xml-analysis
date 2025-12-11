#ifndef PARSER_H  // ADD THIS LINE
#define PARSER_H  // ADD THIS LINE

#include <iostream>
#include <vector>
#include <string>
#include "tokenizer.h"

using namespace std;

struct Node
{
    string tag;
    vector<pair<string,string>> attributes;  // for attributes(if exist)
    vector<Node*> children;
    string text;
};



class NodeClass
{
private:
    string tag;
    vector<pair<string,string>> attributes;  // for attributes(if exist)
    vector<NodeClass*> children;
    string text;

public:
    NodeClass(string tag);
    void addAttribute(string name, string value);  // for attributes(if exist)
    void addChild(NodeClass* child);
    void appendText(string t);  //appending text content to the node
    string getTag();
    vector<pair<string, string>> getAttributes();  // for attributes(if exist)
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
#endif // PARSER_H  // ADD THIS LINE
