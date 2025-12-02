cmake_minimum_required(VERSION 3.16)
project(XmlAnalysis)

set(CMAKE_CXX_STANDARD 17)

# Add executable with BOTH main.cpp and XMLReader.cpp
add_executable(XmlAnalysis
    main.cpp
    engine/src/XMLReader.cpp
)
add_executable(XmlAnalysis
    main.cpp
    engine/src/XMLReader.cpp
)

# Tell CMake where to find headers
target_include_directories(XmlAnalysis PRIVATE engine/include)
