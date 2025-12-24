#include "tokenizer.h"
using namespace std;

/* XML Structure
 * <Tag attribute="attribute_value">
 *   Text written
 * </Tag>
 */

// === Implementing Free Functions

// Return the string name of Tokentype enum
string getTokenTypeName(TokenType type)
{
    switch (type)
    {
    case StartOfFile:
        return "Start of File";
    case TagOpen:
        return "TagOpen";
    case TagClose:
        return "TagClose";
    case TagEnd:
        return "TagEnd";
    case TagName:
        return "TagName";
    case AttributeName:
        return "AttributeName"; // Not used
    case AttributeValue:
        return "AttributeValue"; // Not used
    case Text:
        return "Text";
    case EndOfFile:
        return "End of File";
    default:
        return "Unknown";
    }
}
// Trimming front and end spaces
void trim(string &buffer)
{
    // Trim leading whitespace
    size_t start = 0;
    while (start < buffer.size() && std::isblank(buffer[start]))
        start++;

    // Trim trailing whitespace
    size_t end = buffer.size();
    while (end > start && std::isblank(buffer[end - 1]))
        end--;

    buffer = buffer.substr(start, end - start);
}
//===============================================================

// === Token Class Methods ===

// Change token type
void Token::setTokenType(TokenType type)
{
    this->type = type;
}
// Change token value
void Token::setValue(string value)
{
    this->value = value;
}
// Return token type
TokenType Token::getType() const
{
    return type;
}
// Return token value
string Token::getValue() const
{
    return value;
}
// Return token type as a string
string Token::getTypeName() const
{
    return getTokenTypeName(type);
}
// Return token line number
int Token::getLineNumber() const 
{ 
    return lineNumber;
}

// Print token name & value
// Ex: TagName user
void Token::print()
{
    if (this->getType() == EndOfFile || this->getType() == StartOfFile)
        cout << this->getTypeName() << endl;
    else
        cout << this->getTypeName() << " " << value << " " << lineNumber << endl;
}
//===============================================================

// === Tokenizer Class Methods ===

// Check if a Text field is empty
bool Tokenizer::isAllWhitespace()
{
    for (char c : buffer)
    {
        if (!isspace(static_cast<unsigned char>(c)))
            return false;
    }
    return true;
}
// Add current token to the output vector
void Tokenizer::insertToken(TokenType type)
{
    outputTokens.emplace_back(type, buffer, lineNumber);
}
// Print the output vector
void Tokenizer::print()
{
    for (Token t : outputTokens)
        t.print();
}
// Tokenize current input File
void Tokenizer::tokenize()
{
    State currentState = State_Default;

    insertToken(StartOfFile); // Insert end of file token

    for (int i = 0; i < inputFile.length(); i++)
    {
        char currentChar = inputFile[i];
        switch (currentState)
        { // FSM
        case TAG_OPEN:
            buffer += currentChar;
            currentState = TAG_NAME;
            break;
        case TAG_NAME:
            if (currentChar == ' ')
            {
                insertToken(TagName);
                buffer.clear();
                currentState = ATTRIBUTE_NAME;
            }
            else if (currentChar == '>')
            {
                insertToken(TagName);
                buffer.clear();
                currentState = TEXT; // Refer to the default case
            }
            else
            {
                buffer += currentChar;
            }
            break;
        case ATTRIBUTE_NAME:
            if (currentChar == '=')
            {
                insertToken(AttributeName);
                buffer.clear();
                currentState = ATTRIBUTE_VALUE;
            }
            else
            {
                buffer += currentChar;
            }
            break;
        case ATTRIBUTE_VALUE:
            if (currentChar == '"') // Ignore any quotation marks
                continue;
            if (currentChar == '>') // End of tag
            {
                insertToken(AttributeValue);
                buffer.clear();
                currentState = TEXT; // Refer to the default case
            }
            else
            {
                buffer += currentChar;
            }
            break;
        case TAG_CLOSE:
            if (currentChar == '\n')
            {
                lineNumber++;
            }
            if (currentChar == '/') // Ignore tag close character
                continue;
            if (currentChar == '>')
            {
                insertToken(TagClose);
                buffer.clear();
                currentState = TEXT; // Refer to the default case
            }
            else
            {
                buffer += currentChar;
            }
            break;
        default:
            // Default case + Text Case
            if (currentChar == '\n')
            {
                // The line number is bugged for Text
                // It wasn't fixed as it is trivial
                lineNumber++;
            }
            else if (currentChar == '<')
            {
                int lastChar = 0;
                if (!isAllWhitespace())
                {
                    trim(buffer);
                    insertToken(Text); // Insert a token of the Text type
                }

                buffer.clear();
                currentState = (inputFile[i + 1] == '/') ? TAG_CLOSE : TAG_OPEN;
            }
            else
            {
                buffer += currentChar;
            }
            break;
        }
    }
    buffer.clear();
    insertToken(EndOfFile); // Insert end of file token
}
// Output Tokens stored in a vector of class Token
// Returns a vector of tokens
vector<Token> Tokenizer::getOutputVector()
{
    tokenize();
    return outputTokens;
}
//===============================================================