#include "minify.h"
#include <fstream>
#include <iostream>
#include <cctype>
#include <string>

using namespace std;

// This function receives the full XML content as a string
// and returns a new string where all unnecessary spaces and new lines are removed
string minifyXML(const string &input)
{
    string output;         // Holds the final compact XML result
    bool inTag = false;    // True when we are inside an XML tag < ... >
    bool inQuotes = false; // True when we are inside quotes within a tag
    char quoteChar = '\0'; // Stores which type of quote is being used (' or ")

    // Loop through every character in the XML input
    for (size_t i = 0; i < input.length(); i++)
    {
        char c = input[i]; // Current character being processed

        // ----- QUOTE HANDLING -----
        // If we encounter a quote inside a tag, we either enter or exit quoted text
        if ((c == '\'' || c == '"') && inTag)
        {
            if (!inQuotes)
            {
                inQuotes = true; // Enter quote mode
                quoteChar = c;   // Store the type of quote
            }
            else if (c == quoteChar)
            {
                inQuotes = false; // Exit quote mode
            }
            output += c; // Always keep quoted characters
        }

        // ----- TAG START -----
        // Detect the beginning of a tag
        else if (c == '<' && !inQuotes)
        {
            inTag = true; // Now inside a tag
            output += c;  // Keep the '<'
        }

        // ----- TAG END -----
        // Detect the end of a tag
        else if (c == '>' && !inQuotes)
        {
            inTag = false;    // Tag finished
            inQuotes = false; // Reset quote status
            output += c;      // Keep the '>'
        }

        // ----- INSIDE A TAG -----
        else if (inTag)
        {
            if (inQuotes)
            {
                // Inside attribute value → keep everything exactly as it is
                output += c;
            }
            else
            {
                // Inside the tag name or attributes (but not in quotes)
                // Here we remove unnecessary extra spaces and new lines
                if (c == ' ' || c == '\n' || c == '\t')
                {

                    // Skip all repeated whitespace characters
                    size_t j = i + 1;
                    while (j < input.length() &&
                           (input[j] == ' ' || input[j] == '\n' || input[j] == '\t'))
                    {
                        j++;
                    }

                    // Only add a single space if it's logically needed
                    if (j < input.length() && input[j] != '>' && input[j] != '/')
                    {
                        if (!output.empty() && output.back() != ' ')
                        {
                            output += ' ';
                        }
                    }

                    // Move the loop index forward after skipping
                    i = j - 1;
                }
                else
                {
                    // Any normal character inside the tag is copied directly
                    output += c;
                }
            }
        }

        // ----- TEXT CONTENT BETWEEN TAGS -----
        else
        {
            // This part handles text between tags (not tag names or attributes)
            if (c == ' ' || c == '\n' || c == '\t')
            {

                // Remove repeated spaces and new lines between words
                if (!output.empty() && output.back() != ' ' && output.back() != '<')
                {

                    size_t j = i + 1;
                    while (j < input.length() &&
                           (input[j] == ' ' || input[j] == '\n' || input[j] == '\t'))
                    {
                        j++;
                    }

                    // Only insert one space if text continues (not a new tag)
                    if (j < input.length() && input[j] != '<')
                    {
                        output += ' ';
                    }

                    i = j - 1;
                }
            }
            else
            {
                // Normal text characters are copied as they are
                output += c;
            }
        }
    }

    // Return the fully minified XML content
    return output;
}

// This function handles reading from an input XML file,
// calling the minifier, and writing the result to an output file
string minifyXMLFile(const string &inputFileName, const string &outputFileName)
{
    // Open input file
    ifstream in(inputFileName);
    if (!in.is_open())
    {
        cerr << "Error: Cannot open " << inputFileName << endl;
        return "";
    }

    // Read the entire file into a single string
    string content;
    char c;
    while (in.get(c))
    {
        content += c;
    }
    in.close();

    // Minify the file content
    string data = minifyXML(content);

    // Create the output file
    ofstream out(outputFileName);
    if (!out.is_open())
    {
        cerr << "Error: Cannot create " << outputFileName << endl;
        return "";
    }

    // Write the minified XML into the output file
    out << data;
    out.close();

    return data; // Successfully completed
}
