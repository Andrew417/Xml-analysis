#include "CLI.h"
#include "minify.h"
#include <filesystem>
#include <iostream>

using namespace std;

bool runMinify(const string &inputFile, const string &outputFile)
{
    filesystem::create_directories("resources/data"); // ensure directory exists
    if (!::minifyXMLFile(inputFile, outputFile))      // call your existing function
    {
        cerr << "Minification failed for " << inputFile << endl;
        return false;
    }
    return true;
}

// Similarly, implement runVerify, runFormat, runJson, runCompress, runDecompress
// Each function handles the logic, error reporting, printing, and optional file creation
