#ifndef TEST_COMPRESSION_H
#define TEST_COMPRESSION_H

#include <string>
#include <unordered_map>
using namespace std;

class CompressionTest
{
private:
    static unordered_map<std::string, int> pairsCounted;
    static string originalString;
    static string compressedResult;
public:
    CompressionTest(const string &stringFile, char replacingChar);

    static void testCountingPair(const string &stringFile);
    static void testFreqPair();
    static void testReplacePair(const string &stringFile, char replacingChar);
    static void testCompress(const string &input);
    static void testDecompress(const string &original, const string &compressed);
    static void testStore();
    static void testLoad();
};

#endif
