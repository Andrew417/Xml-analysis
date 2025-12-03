#include "xml_reader.h"
#include <fstream>
#include <sstream>
#include <iostream>

std::string readXmlFile()
{
    // File path
    std::string filePath = "resources/data/input_sample.xml";

    // Try different paths for different IDEs
    std::string paths[] = {
        filePath,               // VS Code
        "../../../" + filePath, // Qt Creator
        "../../" + filePath     // Other
    };

    for (const auto &path : paths)
    {
        std::ifstream file(path);

        if (file.is_open())
        {
            std::stringstream buffer;
            buffer << file.rdbuf();
            file.close();
            return buffer.str();
        }
    }

    std::cerr << "Error: Cannot open file: " << filePath << std::endl;
    return "";
}