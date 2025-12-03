#include <iostream>
#include "level1/xml_reader.h"
using namespace std;

int main()
{
    // reading the file
    string inputFile = readXmlFile();
    cout << inputFile << endl;

    return 0;
}