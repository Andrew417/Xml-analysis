#include "CLI.h"
#include <iostream>
#include <string>

using namespace std;

// to make code work from terminal add this to use environment variables
// {YOUR_ROOT_PATH}\Xml-analysis\build , replace your YOUR_ROOT_PATH with your root path
int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        cerr << "Error: No command provided." << endl;
        return 1;
    }

    string command = argv[1];
    string inputFile;
    string outputFile;
    bool fixErrors = false;

    // Parse arguments
    for (int i = 2; i < argc; ++i)
    {
        string arg = argv[i];
        if (arg == "-i" && i + 1 < argc)
            inputFile = argv[++i];
        else if (arg == "-o" && i + 1 < argc)
            outputFile = argv[++i];
        else if (arg == "-f")
            fixErrors = true;
    }

    // Route commands
    if (command == "mini")
    {
        string result = runMinify(inputFile, outputFile);
        return result.empty() ? 1 : 0; // ✅ 0 = success, 1 = failure
    }
    else
    {
        cerr << "Error: Unknown command: " << command << endl;
        return 1;
    }
}