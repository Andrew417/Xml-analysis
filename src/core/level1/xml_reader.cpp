#include "xml_reader.h"
#include <fstream>
#include <sstream>
#include <iostream>

std::string readXmlFile()
{
    const std::string &filePath = "resources/data/input_sample.xml";
    std::ifstream file(filePath);

    if (!file.is_open())
    {
        std::cerr << "Error: Cannot open file: " << filePath << std::endl;
        return "";
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();

    return buffer.str();
}