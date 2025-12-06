#ifndef MINIFYING_H
#define MINIFYING_H

#include <string>
using namespace std;

// Function that takes the whole XML content as a string
// and returns the minified version of it
string minifyXML(const string &input);

// Function that reads an XML file, applies minification,
// and saves the result into another file
string minifyXMLFile(const string &inputFile, const string &outputFile);

#endif
