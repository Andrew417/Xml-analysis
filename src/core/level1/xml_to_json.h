#ifndef XML_TO_JSON_H
#define XML_TO_JSON_H

#include <string>
#include <sstream>
#include <vector>
#include <map>
#include <unordered_map>
#include "parser.h" // NodeClass

std::string convertXmlToJson(NodeClass *root, int indentSize = 2);

std::string xmlToJsonWrapper(std::string &input, std::string &out);

#endif