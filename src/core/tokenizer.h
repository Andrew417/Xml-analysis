#include <bits/stdc++.h>
using namespace std;

// === Enums ===
enum State
{                    // States of tokenizer (FSM Style)
    TEXT,            // Outside of any tag
    TAG_OPEN,        // Encounter a tag (opening or closing)
    TAG_NAME,        // Encounter tag name
    ATTRIBUTE_NAME,  // Encounter attribute name
    ATTRIBUTE_VALUE, // Encounter attribute value
    TAG_CLOSE,       // End of a tag (goimg outside a tag)
    Default          // At the start
};

enum TokenType
{                   // Type of used tokens
    Sof,            // Start of File
    TagOpen,        // <
    TagClose,       // </
    TagEnd,         // >
    TagName,        // book, price, title
    AttributeName,  // id, currency
    AttributeValue, // "1", "USD"
    Text,           // raw text
    Eof             // end of input
};
//===========================

// === Classes ===
class Token
{
private:
    TokenType type;    // Token type
    string value = ""; // Token Value
    int lineNumber;    // Line number of tag or text

public:
    // Token Constructor
    Token(TokenType type, string value, int lineNumber)
    {
        this->type = type;
        this->value = value;
        this->lineNumber = lineNumber;
    }

    // Insert deconstructor & copy constructor

    // === Methods ===

    void setTokenType(TokenType type);
    void setValue(string value);

    TokenType getType();
    string getTypeName();
    string getValue();

    void print();
};

// This class converts an XML file into tokens
class Tokenizer
{
private:
    string inputFile;           // XML File to read
    string buffer = "";         // Current string buffer
    vector<Token> outputTokens; // Vector for storing tokens
    int lineNumber = 1;         // Line number counter

    void insertToken(TokenType type);
    bool isAllWhitespace();

public:
    // Tokenizer constructor
    Tokenizer(string inputFile)
    {
        this->inputFile = inputFile;
    }

    // Insert deconstructor & copy constructor

    void tokenize();

    vector<Token> getOutputVector();

    void print();
};

// === Functions ===

// Return the string name of Tokentype enum
string getTokenTypeName(TokenType type)
{
    switch (type)
    {
    case Sof:
        return "Start of File";
    case TagOpen:
        return "Tag Open";
    case TagClose:
        return "Tag Close";
    case TagEnd:
        return "Tag End";
    case TagName:
        return "Tag Name";
    case AttributeName:
        return "Attribute Name";
    case AttributeValue:
        return "Attribute Value";
    case Text:
        return "Text";
    case Eof:
        return "End of File";
    default:
        return "Unknown";
    }
}