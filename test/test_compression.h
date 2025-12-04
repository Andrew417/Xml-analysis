#ifndef TEST_COMPRESSION_H
#define TEST_COMPRESSION_H

#include <string>
using namespace std;

class CompressionTest
{
public:
    static void testCountingPair(const string &stringFile);
    CompressionTest(const string &stringFile);
};

#endif
