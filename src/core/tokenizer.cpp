#include "tokenizer.h"
using namespace std;

/* XML Structure
 * <Tag attribute="attribute_value">
 *   Text written
 * </Tag>
 */
void Tokenizer::insertToken(TokenType type)
{
    outputTokens.emplace_back(type, buffer, lineNumber);
}

void Tokenizer::print()
{
    for (TokenClass t : outputTokens)
        t.print();
}
vector<TokenClass> Tokenizer::tokenize()
{
    string inputFile;
    int lineNumber;
    State currentState = Default;

    for (int i = 0; i < inputFile.length(); i++)
    {
        char currentChar = inputFile[i];
        switch (currentState)
        {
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
            if (currentChar == '"')
                continue;
            else if (currentChar == '>')
            {
                insertToken(AttributeValue);
                buffer.clear();
                currentState = TEXT; // Refer to the default case
                continue;
            }
            else
            {
                buffer += currentChar;
            }
            break;
        case TAG_CLOSE:
            if (currentChar == '/')
                continue;
            else if (currentChar == '>')
            {
                insertToken(TagClose);
                buffer.clear();
                currentState = TEXT; // Refer to the default case
                continue;
            }
            else
            {
                buffer += currentChar;
            }
            break;
        default:
            if (currentChar == '\n')
                lineNumber++;
            else if (currentChar == '<')
            {
                insertToken(Text);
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
    insertToken(Eof);
    return outputTokens;
}