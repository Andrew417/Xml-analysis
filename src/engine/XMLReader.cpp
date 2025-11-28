#include "../include/XMLReader.h"

string XMLReader::readFile(const filesystem::path &filepath)
{
    ifstream file(filepath);
    if (!file)
    {
        throw runtime_error("Cannot open file: " + filepath.string());
    }

    stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}
