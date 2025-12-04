#ifndef TEST_COMPRESSION_H
#define TEST_COMPRESSION_H

#include <string>
#include <unordered_map>
using namespace std;

class CompressionTest
{
private:
    static unordered_map<std::string, int> pairsCounted;

public:
    CompressionTest(const string &stringFile, char replacingChar);

    static void testCountingPair(const string &stringFile);
    static void testFreqPair();
    static void testReplacePair(const string &stringFile, char replacingChar);
};

#endif
