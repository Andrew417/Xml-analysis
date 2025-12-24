#include "minify.h"
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

// Main function to minify XML string by removing unnecessary whitespace
string minifyXML(const string& input)
{
    string output;        // Stores the final minified XML
    bool inTag = false;   // Tracks if we're currently inside an XML tag
    
    // Process each character in the input string
    for (size_t i = 0; i < input.length(); i++) {
        char c = input[i];
        
        // Detect start of XML tag
        if (c == '<') {
            inTag = true;    // Enter tag mode
            output += c;     // Keep the opening bracket
        }
        // Detect end of XML tag  
        else if (c == '>') {
            inTag = false;   // Exit tag mode
            output += c;     // Keep the closing bracket
        }
        // Processing inside XML tags
        else if (inTag) {
            // Remove all whitespace (spaces, newlines, tabs) inside tags
            if (c != ' ' && c != '\n' && c != '\t') {
                output += c;  // Keep only non-whitespace characters
            }
        }
        // Processing text content between tags
        else {
            // Handle whitespace in text content
            if (c == ' ' || c == '\n' || c == '\t') {
                // Only process if output isn't empty and last character isn't space, <, or >
                if (!output.empty() && output.back() != ' ' && 
                    output.back() != '<' && output.back() != '>') {
                    
                    // Skip all consecutive whitespace characters
                    size_t j = i + 1;
                    while (j < input.length() && 
                          (input[j] == ' ' || input[j] == '\n' || input[j] == '\t')) {
                        j++;
                    }
                    
                    // Only add a space if next character isn't a tag opening
                    if (j < input.length() && input[j] != '<') {
                        output += ' ';
                    }
                    
                    i = j - 1;  // Jump ahead past processed whitespace
                }
            }
            // Keep all non-whitespace text characters
            else {
                output += c;
            }
        }
    }
    
    return output;  // Return minified XML string
}

// Function to minify an entire XML file
bool minifyXMLFile(const string& inputFile, const string& outputFile)
{
    // Open input file
    ifstream in(inputFile);
    if (!in.is_open()) {
        cerr << "Error: Cannot open " << inputFile << endl;
        return false;  // Return failure if file can't be opened
    }

    // Read entire file content into a string
    string content;
    char c;
    while (in.get(c)) {
        content += c;
    }
    in.close();  // Close input file

    // Minify the XML content
    string result = minifyXML(content);

    // Open output file
    ofstream out(outputFile);
    if (!out.is_open()) {
        cerr << "Error: Cannot create " << outputFile << endl;
        return false;  // Return failure if output file can't be created
    }

    // Write minified content to output file
    out << result;
    out.close();  // Close output file

    return true;  // Return success
}