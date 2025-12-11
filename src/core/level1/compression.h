#ifndef COMPRESSION_H
#define COMPRESSION_H

#include <iostream>
#include <map>
#include <unordered_map>
using namespace std;

class Compression
{
private:
public:
    static unordered_map<unsigned char, string> dictionary;
    static unordered_map<string, int> countingPair(const string &Minified); // need to implmement unordered_map Data structure
    static string mostCommonPair(const unordered_map<string, int> &pairCount);
    static string replacePair(const string &minified, const string &pair, char replacement);
    static string compress(const string &input);
    static string decompress(const string &compressed);
    static void load(const string &inputComp, const string &outputXml);
    static void store(const string &inputXml, const string &outputComp);
};

#endif