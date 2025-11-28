#include <iostream>
#include <filesystem>
#include "engine/include/XMLReader.h"

using namespace std;
using namespace std::filesystem;

int main()
{
    path xmlPath("engine/data/sample_input.xml");

    try
    {
        string sampleInput = XMLReader::readFile(xmlPath);
        cout << "File content:\n"
             << sampleInput << endl;
    }
    catch (const exception &e)
    {
        cerr << e.what() << endl;
    }

    return 0;
}
