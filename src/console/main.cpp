#include "CLI.h"
#include <iostream>
#include <string>

using namespace std;

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        cout << "No command provided.\n";
        return 1;
    }

    string command = argv[1];

    // Optional arguments
    string inputFile;
    string outputFile;
    bool fixErrors = false; // for verify

    // Parse flags: very minimal generic parser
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

    if (command == "mini")
        return runMinify(inputFile, outputFile) ? 0 : 1;
    else
    {
        cout << "Unknown command: " << command << endl;
        return 1;
    }
}
