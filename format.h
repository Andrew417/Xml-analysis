// Formatter.h
// XML Formatter - Makes XML pretty with indentation
// Handles XML trees and strings, NOT files

#ifndef XML_FORMATTER_H
#define XML_FORMATTER_H

#include <string>
#include <vector>
#include <utility>
using namespace std;

class NodeClass;

class XmlFormatter {
public:
    // Format a parsed XML tree into pretty string
    static string formatTree(NodeClass* rootNode, int indentSize = 4);
    
    // Format an XML string directly
    static string formatXmlString(const string& xmlString, int indentSize = 4);
    
private:
    // Helper: Format one node and its children
    static void formatNode(NodeClass* node, 
                          string& result, 
                          int currentIndent, 
                          int indentSize);
    
    // Helper: Make text safe for XML
    static string escapeXmlContent(const string& content);
    
    // Helper: Create indentation spaces
    static string createIndent(int level, int indentSize);
    
    // Helper: Format attributes list
    static string formatAttributes(const vector<pair<string, string>>& attributes);
};

#endif
