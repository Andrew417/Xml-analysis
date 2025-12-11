#include "xml_to_json.h"
#include <cctype>
#include <cmath>
#include <limits>
#include <sstream>

// Helper: escape JSON special characters
std::string escapeJsonString(const std::string &input)
{
    std::ostringstream ss;
    ss.str().reserve(input.size() * 1.2); // Reserve space to reduce reallocations

    for (char c : input)
    {
        switch (c)
        {
        case '\"':
            ss << "\\\"";
            break;
        case '\\':
            ss << "\\\\";
            break;
        case '\b':
            ss << "\\b";
            break;
        case '\f':
            ss << "\\f";
            break;
        case '\n':
            ss << "\\n";
            break;
        case '\r':
            ss << "\\r";
            break;
        case '\t':
            ss << "\\t";
            break;
        default:
            // Handle control characters (0x00-0x1F)
            if (static_cast<unsigned char>(c) < 0x20)
            {
                ss << "\\u00"
                   << "0123456789abcdef"[(c >> 4) & 0xF]
                   << "0123456789abcdef"[c & 0xF];
            }
            else
            {
                ss << c;
            }
            break;
        }
    }
    return ss.str();
}

// Helper: improved number detection
bool isNumber(const std::string &s)
{
    if (s.empty())
        return false;

    // Trim whitespace
    size_t start = 0, end = s.length();
    while (start < end && std::isspace(s[start]))
        start++;
    while (end > start && std::isspace(s[end - 1]))
        end--;

    if (start >= end)
        return false;

    // Use strtod for validation
    char *endPtr;
    errno = 0;
    double val = strtod(s.c_str() + start, &endPtr);

    // Check if entire string was consumed and no overflow occurred
    return endPtr == (s.c_str() + end) && errno != ERANGE &&
           !std::isnan(val) && !std::isinf(val);
}

bool isBool(const std::string &s)
{
    return s == "true" || s == "false";
}

bool isNull(const std::string &s)
{
    return s == "null";
}

// Helper: convert value to JSON literal
std::string valueToJsonLiteral(const std::string &s)
{
    // Trim whitespace for checking
    std::string trimmed = s;
    size_t start = trimmed.find_first_not_of(" \t\n\r");
    size_t end = trimmed.find_last_not_of(" \t\n\r");

    if (start != std::string::npos)
        trimmed = trimmed.substr(start, end - start + 1);
    else
        trimmed = "";

    if (isNumber(trimmed) || isBool(trimmed) || isNull(trimmed))
        return trimmed;

    return "\"" + escapeJsonString(s) + "\"";
}

// Helper: generate indentation
std::string indentStr(int level, int indentSize)
{
    return std::string(level * indentSize, ' ');
}

// Helper: trim whitespace from text content
std::string trimText(const std::string &text)
{
    size_t start = text.find_first_not_of(" \t\n\r");
    if (start == std::string::npos)
        return "";
    size_t end = text.find_last_not_of(" \t\n\r");
    return text.substr(start, end - start + 1);
}

// Recursive function to convert NodeClass to JSON
void nodeToJson(NodeClass *node, std::ostringstream &out, bool pretty, int level, int indentSize)
{
    if (!node)
    {
        out << "null";
        return;
    }

    std::string indent = pretty ? indentStr(level, indentSize) : "";
    std::string indentChild = pretty ? indentStr(level + 1, indentSize) : "";
    std::string newline = pretty ? "\n" : "";
    std::string space = pretty ? " " : "";

    bool hasAttrs = !node->getAttributes().empty();
    bool hasChildren = !node->getChildren().empty();
    std::string trimmedText = trimText(node->getText());
    bool hasText = !trimmedText.empty();

    // Special case: if node has only text and no attributes/children
    // Output just the text value (more compact JSON)
    if (!hasAttrs && !hasChildren && hasText)
    {
        out << valueToJsonLiteral(trimmedText);
        return;
    }

    // Start JSON object
    out << "{" << newline;

    bool firstField = true;

    // Add attributes (sorted for consistency)
    std::map<std::string, std::string> sortedAttrs(
        node->getAttributes().begin(),
        node->getAttributes().end());

    for (const auto &attr : sortedAttrs)
    {
        if (!firstField)
            out << "," << newline;
        out << indentChild << "\"@" << attr.first << "\":" << space
            << valueToJsonLiteral(attr.second);
        firstField = false;
    }

    // Group children by tag name for arrays
    std::map<std::string, std::vector<NodeClass *>> groups; // Use map for sorted output
    for (auto child : node->getChildren())
    {
        groups[child->getTag()].push_back(child);
    }

    // Add children
    for (const auto &kv : groups)
    {
        if (!firstField)
            out << "," << newline;
        out << indentChild << "\"" << kv.first << "\":" << space;

        if (kv.second.size() > 1)
        {
            // JSON array for multiple elements with same tag
            out << "[" << newline;
            for (size_t i = 0; i < kv.second.size(); ++i)
            {
                if (i > 0)
                    out << "," << newline;
                if (pretty)
                    out << indentStr(level + 2, indentSize);
                nodeToJson(kv.second[i], out, pretty, level + 2, indentSize);
            }
            out << newline << indentChild << "]";
        }
        else
        {
            // Single object
            nodeToJson(kv.second[0], out, pretty, level + 1, indentSize);
        }
        firstField = false;
    }

    // Add text content if present
    if (hasText)
    {
        if (!firstField)
            out << "," << newline;
        out << indentChild << "\"#text\":" << space
            << valueToJsonLiteral(trimmedText);
        firstField = false;
    }

    // Close JSON object
    out << newline << indent << "}";
}

// Top-level function
std::string convertXmlToJson(NodeClass *root, int indentSize)
{
    bool pretty = true;
    if (!root)
        return "{}";

    std::ostringstream out;
    std::string space = pretty ? " " : "";
    std::string newline = pretty ? "\n" : "";

    out << "{" << newline;
    if (pretty)
        out << indentStr(1, indentSize);
    out << "\"" << root->getTag() << "\":" << space;
    nodeToJson(root, out, pretty, 1, indentSize);
    if (pretty)
        out << newline;
    out << "}";

    return out.str();
}

string xmlToJsonWrapper(std::string &inputPath, std::string &outputPath)
{
    // Read XML file
    std::ifstream inFile(inputPath);
    if (!inFile.is_open())
        return "";

    std::stringstream buffer;
    buffer << inFile.rdbuf();
    std::string xmlContent = buffer.str();
    inFile.close();

    // Parse the XML content
    Tokenizer tokenizer(xmlContent);
    std::vector<Token> tokens = tokenizer.getOutputVector();
    Parser parser(tokens);
    NodeClass *root = parser.parse();
    std::string content = convertXmlToJson(root, 2);

    // Write JSON file
    std::ofstream jsonFile(outputPath);
    jsonFile << content;
    jsonFile.close();

    parser.deleteTree(root);
    return content;
}