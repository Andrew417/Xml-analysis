#include "tokenizer.h"
using namespace std;

/* XML Structure
 * <Tag attribute="attribute_value">
 *   Text written
 * </Tag>
 */
bool Tokenizer::isAllWhitespace() {
    for (char c : buffer) {
        if (!isspace(static_cast<unsigned char>(c)))
            return false;
    }
    return true;
}
void Tokenizer::insertToken(TokenType type)
{
    outputTokens.emplace_back(type, buffer, lineNumber);
}
void Tokenizer::print()
{
    for (Token t : outputTokens)
        t.print();
}
void Tokenizer::tokenize()
{
    int lineNumber;
    State currentState = Default;

    insertToken(Sof); // Insert end of file token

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
                lineNumber++;
            }
            else if (currentChar == '<')
            {
                if (!isAllWhitespace())
                    insertToken(Text); // Insert a token of the Text type
                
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
    insertToken(Eof); // Insert end of file token
}
vector<Token> Tokenizer::getOutputVector()
{
    tokenize();
    return outputTokens;
}