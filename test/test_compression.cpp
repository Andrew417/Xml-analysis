#include "test_compression.h"
#include "../src/core/level1/compression.h"
#include <iostream>
using namespace std;

void CompressionTest::testCountingPair(const string &stringFile)
{
    cout << "1) Testing countingPair" << endl;
    auto result = Compression::countingPair(stringFile);
    cout << "Most frequent pair: " << result.first
         << " with count: " << result.second << endl;
}

CompressionTest::CompressionTest(const string &stringFile)
{
    cout << "Compression Tests Initiated!" << endl;
    testCountingPair(stringFile);
    cout << endl;
}
