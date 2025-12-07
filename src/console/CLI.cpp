#include "CLI.h"
#include "minify.h"
#include <filesystem>

using namespace std;

const string DATA_PATH = "resources/data/";

string runMinify(const string &inputFile, const string &outputFile)
{
    filesystem::create_directories(DATA_PATH);

    string input = DATA_PATH + inputFile;
    string output = DATA_PATH + outputFile;

    return minifyXMLFile(input, output);
}