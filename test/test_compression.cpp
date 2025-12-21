#include "test_compression.h"
#include "../src/core/level1/compression.h"
#include <iostream>

using namespace std;

// Definition of static variable
unordered_map<string, int> CompressionTest::pairsCounted;
string CompressionTest::originalString = "";
string CompressionTest::compressedResult = "";

CompressionTest::CompressionTest(const string &stringFile, char replacingChar)
{
    cout << "== Compression Tests Initiated! ==" << endl;

    originalString = stringFile;
    
    testCountingPair(stringFile);
    testFreqPair();
    testReplacePair(stringFile, replacingChar);
    testCompress(stringFile);
    testDecompress(originalString, compressedResult);
    //testStore();
    testLoad();
    cout << "Compression Tests Finished." << endl;
}

void CompressionTest::testCountingPair(const string &stringFile)
{
    cout << "1) Testing countingPair..." << endl;
    pairsCounted = Compression::countingPair(stringFile);
    cout << "Pairs counted: " << pairsCounted.size() << endl;
}

void CompressionTest::testFreqPair()
{
    cout << "2) Testing mostCommonPair..." << endl;
    string mostFreqPair = Compression::mostCommonPair(pairsCounted);
    cout << "Most Frequent Pair: " << mostFreqPair << endl;
}

void CompressionTest::testReplacePair(const string &minfiedFile, char replacingChar)
{
    cout << "3) Testing replacePair..." << endl;
    string mostFreq = Compression::mostCommonPair(pairsCounted);
    cout << "before replacement: \n"
         << minfiedFile << endl;
    string replacedString = Compression::replacePair(minfiedFile, mostFreq, replacingChar);
    cout << "String after replacement: \n"
         << replacedString << endl;
}

void CompressionTest::testCompress(const string &input)
{
    cout << "4) Testing compress..." << endl;
    
    Compression::dictionary.clear(); 
    
    cout << "Original string length: " << input.length() << endl;
    
    compressedResult = Compression::compress(input);
    
    cout << "Compressed string length: " << compressedResult.length() << endl;
    cout << "Dictionary size: " << Compression::dictionary.size() << endl;
}

void CompressionTest::testDecompress(const string &original, const string &compressed)
{
    cout << "5) Testing decompress..." << endl;
    
    if (compressed.empty() || original.empty()) {
        cout << "Skipping decompress test: compressed or original string is empty." << endl;
        return;
    }
    
    cout << "Compressed string: \n" << compressed << endl;
    
    string decompressed = Compression::decompress(compressed);
    
    cout << "Decompressed string: \n" << decompressed << endl;

    if (decompressed == original) {
        cout << "SUCCESS: Decompressed string matches the original input." << endl;
    } else {
        cout << "FAILURE: Decompressed string does NOT match the original input." << endl;
    }
}

void CompressionTest::testStore()
{
    cout << "6) Testing store (Simplified)..." << endl;
    
    // Define the dummy file names for the store operation
    const string tempXmlFileName = "Input_sample.xml";
    const string tempCompFileName = "test_output.comp";
    
    // 2. Call the store method (minifies, compresses, and saves to .comp)
    // It will read from 'test_input.xml' and write to 'test_output.comp'.
    Compression::store(tempXmlFileName, tempCompFileName);

    cout << "   - **ACTION REQUIRED:** Verify content of " << tempCompFileName << endl;
}

void CompressionTest::testLoad()
{
    cout << "7) Testing load (Simplified)..." << endl;
    
    const string tempCompFileName = "test_output.comp";
    const string tempReloadXmlFileName = "test_reloaded.xml";
    
    // Clear the dictionary before loading to simulate reading from file only
    Compression::dictionary.clear();
    
    // 1. Call the load method (reads .comp, decompresses, and saves to .xml)
    // It will read from 'test_output.comp' and write to 'test_reloaded.xml'.
    Compression::load(tempCompFileName, tempReloadXmlFileName);
}
