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
    static unordered_map<string, int> countingPair(const string &Minified); // need to implmement unordered_map Data structure
    static string mostCommonPair(const unordered_map<string, int> &pairCount);
    static string replacePair(const string &minified, const string &pair, char replacement);
};

#endif