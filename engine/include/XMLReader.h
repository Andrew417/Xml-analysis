#pragma once
#include <string>
#include <filesystem>
#include <stdexcept>
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

class XMLReader
{
public:
    // Reads the file and returns its contents as a string
    static string readFile(const filesystem::path &filepath);
};
