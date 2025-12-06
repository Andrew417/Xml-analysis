#include <bits/stdc++.h>
using namespace std;

// === Structs ===
/*struct Token
{
    TokenType type;
    string value;
};*/
//===========================

// === Enums ===
enum State
{
    TEXT,
    TAG_OPEN,
    TAG_NAME,
    ATTRIBUTE_NAME,
    ATTRIBUTE_VALUE,
    TAG_CLOSE,
    Default // At the start
};

enum TokenType
{
    TagOpen,  // <
    TagClose, // </
    TagEnd,   // >
    // TagSelfClose,   // />
    TagName,        // book, price, title
    AttributeName,  // id, currency
    AttributeValue, // "1", "USD"
    Text,           // raw text
    Eof             // end of input
};
//===========================

// === Classes ===
class TokenClass
{
private:
    TokenType type;
    string value = "";
    int lineNumber;

public:
    TokenClass(TokenType type, string value, int lineNumber)
    {
        this->type = type;
        this->value = value;
        this->lineNumber = lineNumber;
    }
    void setTokenType(TokenType type)
    {
        this->type = type;
    }
    void setValue(string value)
    {
        this->value = value;
    }
    TokenType getTokenType()
    {
        return type;
    }
    string getValue()
    {
        return value;
    }
    void print(){
        cout << type << " " << value << endl;
    }

};

class Tokenizer
{
private:
    string inputFile;
    string buffer = "";
    vector<TokenClass> outputTokens;
    int lineNumber = 1;

public:
    Tokenizer(string inputFile)
    {
        this->inputFile = inputFile;
    }

    vector<TokenClass> tokenize();

    void insertToken(TokenType type);

    void print();
};

// === Global Variables ===
//vector<Token> tokens;
//vector<TokenClass> medhat;
//string buffer;
//===========================

// === Functions ===
/*void insertTokenStruct(TokenType type)
{
    tokens.push_back({type, buffer});
}*/
