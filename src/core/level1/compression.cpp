#include <bits/stdc++.h>
#include "level1/compression.h"
#include "compression.h"

using namespace std;

unordered_map<string, int> Compression::countingPair(const string &minified)
{
    unordered_map<string, int> pairCount;

    // Count pairs like for the word <user>: <u = 1, se = 1, r> = 1;
    for (size_t i = 0; i + 1 < minified.length(); i += 2)
    {
        pairCount[minified.substr(i, 2)]++;
    }

    // Debugging: to check the output
    // for (const auto &pair : pairCount)
    // {
    //     cout << pair.first << ": " << pair.second << endl;
    // }

    return pairCount;
}

string Compression::mostCommonPair(const unordered_map<string, int> &pairCount)
{
    string highestPair = "";
    int highestCount = 0;

    for (const auto &pair : pairCount)
    {
        if (pair.second > highestCount)
        {
            highestCount = pair.second;
            highestPair = pair.first;
        }
    }
    return highestPair; // if using pairs return {highestPair, highestCount};
}

string Compression::replacePair(const string &minified, const string &pair, char replacement)
{
    string afterReplacement = "";
    size_t i = 0;
    while (i < minified.length())
    {
        if (i < minified.length() - 1 && minified.substr(i, 2) == pair)
        {
            afterReplacement += replacement;
            i += 2;
        }
        else
        {
            afterReplacement += minified[i];
            i++;
        }
    }
    return afterReplacement;
}
