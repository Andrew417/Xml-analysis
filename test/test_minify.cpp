#include "minifying.h"
#include <iostream>

using namespace std;

int main(int argc, char* argv[])
{
    // The program expects exactly 6 arguments:
    // 1 → program name
    // 2 → command (mini)
    // 3 → input flag (-i)
    // 4 → input file name
    // 5 → output flag (-o)
    // 6 → output file name
    if (argc != 6) {
        cout << "Usage:\n";
        cout << "xml_editor mini -i input.xml -o output.xml\n";
        return 1;   // Stop execution if the format is wrong
    }

    // Extract command-line arguments
    string command    = argv[1];   // Should be "mini"
    string inputFlag  = argv[2];   // Should be "-i"
    string inputFile  = argv[3];   // Input XML file name
    string outputFlag = argv[4];   // Should be "-o"
    string outputFile = argv[5];   // Output XML file name

    // Validate the command structure
    if (command != "mini" || inputFlag != "-i" || outputFlag != "-o") {
        cout << "Invalid command format!\n";
        return 1;   // Stop execution if command format is incorrect
    }

    // Call the minification function
    if (minifyXMLFile(inputFile, outputFile)) {
        cout << "XML Minified Successfully.\n";  // Success message
    } else {
        cout << "Error processing files.\n";     // Error message
    }

    return 0;   // Program ended successfully
}
