#include <iostream>
#include "level1/xml_reader.h"
#include "level1/minify.h"
using namespace std;

int main()
{
    // reading the file
    string inputFile = readXmlFile();
    // cout << inputFile << endl;

    string outputFile = "resources/data/Minified_output.xml";
    string minfied_file = minifyXMLFile("resources/data/input_sample.xml", outputFile);
    cout << "Minified XML saved to: " << minfied_file << endl;

    return 0;
}