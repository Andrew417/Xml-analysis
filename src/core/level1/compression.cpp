#include <bits/stdc++.h>
#include "level1/compression.h"

using namespace std;

pair<string, int> Compression::countingPair(const string &minified)
{
    unordered_map<string, int> pairCount;

    // Count pairs like for the word <user>: <u = 1, se = 1, r> = 1;
    for (size_t i = 0; i + 1 < minified.length(); i += 2)
    {
        string p = minified.substr(i, 2);
        pairCount[p]++;
    }

    string highestPair;
    int highestCount = 0;

    // Debugging: to check the output
    // for (const auto &pair : pairCount)
    // {
    //     cout << pair.first << ": " << pair.second << endl;
    // }

    // Find most frequent pair
    for (const auto &pair : pairCount)
    {
        if (pair.second > highestCount)
        {
            highestCount = pair.second;
            highestPair = pair.first;
        }
    }

    return {highestPair, highestCount};
}
