#include <bits/stdc++.h>
#include "level1/compression.h"
#include "compression.h"
#include "minify.h"

using namespace std;

unordered_map<unsigned char, string> Compression::dictionary;
const string DATA_PATH = "resources/data/";

string getFilePath(const string &fileName)
{
    // If caller passed a path (contains a slash or drive letter), use it as-is.
    if (fileName.find_first_of("/\\:") != string::npos)
        return fileName;
    return DATA_PATH + fileName;
}

unordered_map<string, int> Compression::countingPair(const string &minified)
{
    unordered_map<string, int> pairCount;

    // Count pairs like for the word <user>: <u = 1, se = 1, r> = 1;
    for (size_t i = 0; i + 1 < minified.length(); i += 1)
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

string Compression::compress(const string &input)
{
    dictionary.clear();
    string result = input;
    
    // start at one twenty eight to keep standard text safe
    unsigned char nextSymbol = 128;

    while (nextSymbol < 255)
    {
        auto pairs = countingPair(result);

        if (pairs.empty())
            break;

        string mostCommon = mostCommonPair(pairs);
        int count = pairs[mostCommon];
        
        // stop if the count is under four since it is not worth compressing
        if (count < 4)
            break;

        result = replacePair(result, mostCommon, nextSymbol);
        dictionary.insert({nextSymbol, mostCommon});

        nextSymbol++;
    }

    return result;
}

string Compression::decompress(const string &compressed)
{
    string result = compressed;

    // find the highest symbol we used
    unsigned char maxSymbol = 127;
    for (const auto &entry : dictionary)
    {
        if (entry.first > maxSymbol)
        {
            maxSymbol = entry.first;
        }
    }

    // work backwards to handle symbols inside other symbols
    unsigned char symbol = maxSymbol;
    bool processing = true;
    while (processing)
    {
        auto it = dictionary.find(symbol);

        if (it != dictionary.end())
        {
            const string &pair = it->second;

            string symbol_str(1, (char)symbol);

            size_t pos = result.find(symbol_str, 0);

            while (pos != string::npos)
            {
                result.replace(pos, 1, pair);

                // continue searching after the new text to avoid loops
                pos = result.find(symbol_str, pos + pair.length());
            }
        }

        if (symbol == 128)
        {
            processing = false;
        }
        else
        {
            symbol--;
        }
    }

    return result;
}

void Compression::store(const string &inputXml, const string &outputComp)
{
    string inPath = getFilePath(inputXml);
    ifstream inputFile(inPath, ios::binary);
    if (!inputFile.is_open())
    {
        cerr << "Compression::store: cannot open input file: " << inPath << endl;
        return;
    }
    stringstream buffer;
    buffer << inputFile.rdbuf();
    
    // strip whitespace first to make compression better
    string minifiedContent = minifyXML(buffer.str());
    string compressedContent = compress(minifiedContent);

    string outPath = getFilePath(outputComp);
    ofstream outputFile(outPath, ios::binary | ios::trunc);
    if (!outputFile.is_open())
    {
        cerr << "Compression::store: cannot open output file: " << outPath << endl;
        return;
    }

    // write the dictionary size then the keys and values
    uint32_t dict_size = dictionary.size();
    outputFile.write(reinterpret_cast<const char *>(&dict_size), sizeof(dict_size));

    for (auto &entry : dictionary)
    {
        unsigned char key = entry.first;
        uint32_t value_len = entry.second.size();
        outputFile.write(reinterpret_cast<const char *>(&key), sizeof(key));
        outputFile.write(reinterpret_cast<const char *>(&value_len), sizeof(value_len));
        outputFile.write(entry.second.data(), value_len);
    }

    uint32_t compressed_len = compressedContent.size();
    outputFile.write(reinterpret_cast<const char *>(&compressed_len), sizeof(compressed_len));
    outputFile.write(compressedContent.data(), compressed_len);

    outputFile.close();
}

void Compression::load(const string &inputComp, const string &outputXml)
{
    string compPath = getFilePath(inputComp);
    ifstream inputFile(compPath, ios::binary);
    if (!inputFile.is_open())
    {
        cerr << "Compression::load: cannot open compressed file: " << compPath << endl;
        return;
    }
    dictionary.clear();

    // read the dictionary back from the file header
    uint32_t dict_size;
    inputFile.read(reinterpret_cast<char *>(&dict_size), sizeof(dict_size));

    for (uint32_t i = 0; i < dict_size; i++)
    {
        unsigned char key;
        uint32_t value_len;
        inputFile.read(reinterpret_cast<char *>(&key), sizeof(key));
        inputFile.read(reinterpret_cast<char *>(&value_len), sizeof(value_len));

        // read directly into the string buffer
        string value;
        value.resize(value_len);
        inputFile.read(&value[0], value_len);
        dictionary[key] = value;
    }

    uint32_t compressed_len;
    inputFile.read(reinterpret_cast<char *>(&compressed_len), sizeof(compressed_len));

    string compressedContent;
    compressedContent.resize(compressed_len);
    inputFile.read(&compressedContent[0], compressed_len);
    inputFile.close();

    string decompressedContent = decompress(compressedContent);

    string outPath = getFilePath(outputXml);
    ofstream outputFile(outPath);
    if (!outputFile.is_open())
    {
        cerr << "Compression::load: cannot open output file: " << outPath << endl;
        return;
    }
    outputFile << decompressedContent;
    outputFile.close();
}
