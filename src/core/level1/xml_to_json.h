#ifndef XML_TO_JSON_H
#define XML_TO_JSON_H

#include <string>
#include <sstream>
#include <vector>
#include <map>
#include <unordered_map>
#include "parser.h" // NodeClass

std::string convertXmlToJson(NodeClass *root, bool pretty = true, int indentSize = 2);

#endif