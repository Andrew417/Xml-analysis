// Formatter_TB.cpp
// Test bench + Command line interface + File operations
// This handles all file I/O and user interaction

#include "Formatter.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

// Function to read XML from file and format it
bool formatXmlFile(const string& inputPath, const string& outputPath, int indentSize) {
    // Read input file
    ifstream inputFile(inputPath);
    if (!inputFile.is_open()) {
        cerr << "Error: Can't open file: " << inputPath << endl;
        return false;
    }
    
    // Read entire file
    stringstream buffer;
    buffer << inputFile.rdbuf();
    string xmlContent = buffer.str();
    inputFile.close();
    
    if (xmlContent.empty()) {
        cerr << "Error: File is empty: " << inputPath << endl;
        return false;
    }
    
    // Format the XML content
    string formattedXml = XmlFormatter::formatXmlString(xmlContent, indentSize);
    
    // Check for errors
    if (formattedXml.find("Error:") == 0) {
        cerr << formattedXml << endl;
        return false;
    }
    
    // Write to output file
    ofstream outputFile(outputPath);
    if (!outputFile.is_open()) {
        cerr << "Error: Can't create output file: " << outputPath << endl;
        return false;
    }
    
    outputFile << formattedXml;
    outputFile.close();
    
    cout << "
    
    
    Formatted: " << inputPath << " -> " << outputPath << endl;
    return true;
}

// Show help message
void showHelp() {
    cout << "XML Formatter - CSE331 Project" << endl;
    cout << "===============================" << endl;
    cout << "Usage:" << endl;
    cout << "  xml_editor format -i input.xml -o output.xml" << endl;
    cout << "  xml_editor format -i input.xml -o output.xml -s 2" << endl;
    cout << endl;
    cout << "Options:" << endl;
    cout << "  -i    Input XML file" << endl;
    cout << "  -o    Output XML file" << endl;
    cout << "  -s    Indentation size (default: 4)" << endl;
    cout << "  -h    Show this help" << endl;
    cout << endl;
    cout << "Examples:" << endl;
    cout << "  xml_editor format -i ugly.xml -o pretty.xml" << endl;
    cout << "  xml_editor format -i data.xml -o neat.xml -s 2" << endl;
}

// Process command line arguments
int processCommandLine(int argc, char* argv[]) {
    if (argc < 2) {
        showHelp();
        return 1;
    }
    
    string command = argv[1];
    
    // Help command
    if (command == "-h" || command == "--help") {
        showHelp();
        return 0;
    }
    
    // Format command
    if (command == "format") {
        string inputFile, outputFile;
        int indentSize = 4;
        
        // Parse arguments
        for (int i = 2; i < argc; i++) {
            string arg = argv[i];
            
            if (arg == "-i" && i + 1 < argc) {
                inputFile = argv[++i];
            }
            else if (arg == "-o" && i + 1 < argc) {
                outputFile = argv[++i];
            }
            else if (arg == "-s" && i + 1 < argc) {
                try {
                    indentSize = stoi(argv[++i]);
                } catch (...) {
                    cerr << "Invalid indent size" << endl;
                    return 1;
                }
            }
            else {
                cerr << "Unknown option: " << arg << endl;
                showHelp();
                return 1;
            }
        }
        
        // Validate
        if (inputFile.empty()) {
            cerr << "Error: Input file required (-i)" << endl;
            showHelp();
            return 1;
        }
        
        if (outputFile.empty()) {
            // Auto-generate output filename
            size_t dotPos = inputFile.find_last_of('.');
            if (dotPos != string::npos) {
                outputFile = inputFile.substr(0, dotPos) + "_formatted" + inputFile.substr(dotPos);
            } else {
                outputFile = inputFile + "_formatted.xml";
            }
            cout << "Output file: " << outputFile << endl;
        }
        
        // Do the formatting
        cout << "Formatting..." << endl;
        bool success = formatXmlFile(inputFile, outputFile, indentSize);
        
        return success ? 0 : 1;
    }
    else {
        cerr << "Unknown command: " << command << endl;
        showHelp();
        return 1;
    }
}

// Quick test function (runs when no arguments given)
void runQuickTest() {
    cout << "XML Formatter - Quick Test" << endl;
    cout << "==========================" << endl;
    
    // Test 1: Simple XML
    string test1 = "<users><user><id>1</id><name>Alice</name></user></users>";
    cout << "\nTest 1 - Simple XML:" << endl;
    cout << "Input:  " << test1 << endl;
    cout << "Output:\n" << XmlFormatter::formatXmlString(test1, 2) << endl;
    
    // Test 2: Social network XML
    string test2 = "<users><user><id>101</id><name>John</name><posts><post>Hello</post></posts></user></users>";
    cout << "\nTest 2 - Social Network XML:" << endl;
    cout << "Formatted with 4 spaces:\n" << XmlFormatter::formatXmlString(test2, 4) << endl;

    cout << "\n Quick test completed!" << endl;
    cout << "\nFor file formatting, use: xml_editor format -i file.xml -o output.xml" << endl;
}

// Main function
int main(int argc, char* argv[]) {
    // If no arguments, run quick test
    if (argc == 1) {
        runQuickTest();
        return 0;
    }
    
    // Otherwise process command line
    return processCommandLine(argc, argv);
}
