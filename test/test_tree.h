#ifndef TEST_TREE_H
#define TEST_TREE_H

void runAllParserTests();
bool testFromFile(const string &filename);
bool testEmptyElement();
bool testMultipleSiblings();
bool testNestedXML();
bool testXMLWithAttributes();
bool testSimpleXML();
void dfsPrint(NodeClass *node, int indent = 0);

#endif