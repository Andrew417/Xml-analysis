cmake_minimum_required(VERSION 3.16)

project(Xml-analysis VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add include directories
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/level1
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/level2
    ${CMAKE_CURRENT_SOURCE_DIR}/src/console
    ${CMAKE_CURRENT_SOURCE_DIR}/src/GUI
)

# Core library sources
set(CORE_SOURCES
    src/core/parser.cpp
    src/core/tokenizer.cpp
    src/core/parser.h
    src/core/tokenizer.h
    
    src/core/level1/compression.cpp
    src/core/level1/format.cpp
    src/core/level1/minify.cpp
    src/core/level1/verify.cpp
    src/core/level1/xml_reader.cpp
    src/core/level1/xml_to_json.cpp
    src/core/level1/fix.cpp
    src/core/level1/fix.h
    src/core/level1/compression.h
    src/core/level1/format.h
    src/core/level1/minify.h
    src/core/level1/verify.h
    src/core/level1/xml_reader.h
    src/core/level1/xml_to_json.h
    
    src/core/level2/graph.cpp
    src/core/level2/network_analysis.cpp
    src/core/level2/post_search.cpp
    src/core/level2/graph.h
    src/core/level2/network_analysis.h
    src/core/level2/UserNode.hpp
    src/core/level2/UserNode.cpp
    src/core/level2/xml_extractor.hpp
    src/core/level2/xml_extractor.cpp


    test/test_compression.h
    test/test_compression.cpp

    test/TokenizerTest/test_tokenizer.cpp
    test/test_tree.cpp
    test/test_tree.h
)

# Console application sources
set(CONSOLE_SOURCES
    src/console/main_console.cpp
    src/console/CLI.cpp
    src/console/CLI.h
)

# GUI application sources
set(GUI_SOURCES
    src/GUI/app.cpp
    src/GUI/mainwindow.cpp
    src/GUI/linenumbertextedit.cpp
    src/GUI/app.h
    src/GUI/mainwindow.h
    src/GUI/linenumbertextedit.h
)

# ============================================
# CORE LIBRARY (No Qt needed)
# ============================================
add_library(XmlCore STATIC ${CORE_SOURCES})

# ============================================
# CONSOLE APPLICATION (No Qt needed)
# ============================================
add_executable(xml_editor ${CONSOLE_SOURCES})
target_link_libraries(xml_editor PRIVATE XmlCore)

# ============================================
# ENGINE TEST (No Qt needed)
# ============================================
add_executable(Xml-analysis-Engine
    src/core/main_engine.cpp
)
target_link_libraries(Xml-analysis-Engine PRIVATE XmlCore)

# ============================================
# GUI APPLICATION (Qt required - OPTIONAL)
# ============================================
option(BUILD_GUI "Build the Qt GUI application" ON)

if(BUILD_GUI)
    find_package(QT NAMES Qt6 Qt5 COMPONENTS Widgets)
    
    if(QT_FOUND)
        find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
        
        set(CMAKE_AUTOUIC ON)
        set(CMAKE_AUTOMOC ON)
        set(CMAKE_AUTORCC ON)
        
        if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
            qt_add_executable(Xml-analysis-GUI
                MANUAL_FINALIZATION
                ${GUI_SOURCES}
            )
        else()
            add_executable(Xml-analysis-GUI ${GUI_SOURCES})
        endif()
        
        target_link_libraries(Xml-analysis-GUI PRIVATE 
            XmlCore
            Qt${QT_VERSION_MAJOR}::Widgets
        )
        
        set_target_properties(Xml-analysis-GUI PROPERTIES
            MACOSX_BUNDLE TRUE
            WIN32_EXECUTABLE TRUE
        )
        
        if(QT_VERSION_MAJOR EQUAL 6)
            qt_finalize_executable(Xml-analysis-GUI)
        endif()
        
        message(STATUS "Qt found - GUI will be built")
    else()
        message(STATUS "Qt not found - GUI will NOT be built")
    endif()
else()
    message(STATUS "BUILD_GUI is OFF - GUI will NOT be built")
endif()