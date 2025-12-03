#include <iostream>
#include "level1/xml_reader.h"
using namespace std;

int main()
{
    // reading the file
    string inputFile = readXmlFile("resources/data/input_sample.xml");
    // cout << inputFile << endl;

    string minifiedFile = readXmlFile("resources/data/minified.xml");
    cout << minifiedFile << endl;

    return 0;
}