#include "test_compression.h"
#include "../src/core/level1/compression.h"
#include <iostream>

using namespace std;

// Definition of static variable
unordered_map<string, int> CompressionTest::pairsCounted;

CompressionTest::CompressionTest(const string &stringFile, char replacingChar)
{
    cout << "== Compression Tests Initiated! ==" << endl;

    testCountingPair(stringFile);
    testFreqPair();
    testReplacePair(stringFile, replacingChar);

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
    pair<string, int> mostFreq = Compression::mostCommonPair(pairsCounted);
    cout << "Most Frequent Pair: " << mostFreq.first
         << ", Count: " << mostFreq.second << endl;
}

void CompressionTest::testReplacePair(const string &minfiedFile, char replacingChar)
{
    cout << "3) Testing replacePair..." << endl;
    pair<string, int> mostFreq = Compression::mostCommonPair(pairsCounted);
    cout << "before replacement: " << minfiedFile << endl;
    string replacedString = Compression::replacePair(minfiedFile, mostFreq.first, replacingChar);
    cout << "String after replacement: " << replacedString << endl;
}
