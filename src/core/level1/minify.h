#ifndef MINIFYING_H
#define MINIFYING_H

#include <string>

// Function that takes the whole XML content as a string
// and returns the minified version of it
std::string minifyXML(const std::string& input);

// Function that reads an XML file, applies minification,
// and saves the result into another file
bool minifyXMLFile(const std::string& inputFile, const std::string& outputFile);

#endif
