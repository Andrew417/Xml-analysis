#include <iostream>
#include "level1/xml_reader.h"
#include "level1/minify.h"
#include "level1/compression.h"
#include "../test/test_compression.h"
#include <filesystem>
using namespace std;

int main()
{
    // reading the file
    string inputFile = readXmlFile();
    // cout << inputFile << endl;

    string outputFile = "resources/data/Minified_output.xml";
    string minfied_file = minifyXMLFile("resources/data/input_sample.xml", outputFile);
    cout << "Minified XML saved to: " << minfied_file << endl;
    string inputFile = readXmlFile("resources/data/input_sample.xml");
    // cout << inputFile << endl;

    string minifiedFile = readXmlFile("resources/data/minified.xml");
    // cout << minifiedFile << endl;

    cout << "Before Compression: size = " << inputFile.length() << endl;

    // character to replace the most frequent pair , should be non used in the file
    unsigned char c = 128;

    // testing compression
    CompressionTest test1(minifiedFile, c);
    return 0;
}