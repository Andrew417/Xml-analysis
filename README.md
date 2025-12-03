

# 📝 XML Editor & Social Network Analyzer

![Project Banner](docs/screenshots/banner.png) <!-- optional banner image -->

## 🔍 Overview

This project is a **C++ XML Editor** with **GUI and CLI**, designed to parse, manipulate, and analyze XML files representing users in a social network. It provides a **full suite of XML operations**, including minifying, formatting, consistency checking, XML → JSON conversion, and compression/decompression.

Additionally, **Level 2 features** include graph representation of users, network analysis, and post search capabilities.

---

## 🚀 Features

### Level 1 — Core XML Operations

* ✂️ **Minify XML** — remove unnecessary whitespace
* 🖋 **Format XML** — prettify XML with proper indentation
* ✅ **Consistency Check & Fix** — detect missing or mismatched tags and optionally fix them
* 🔄 **XML → JSON Conversion**
* 🗜 **Compression & Decompression** — reduce XML file size with custom encoding

### Level 2 — Social Network Analysis

* 🕸 **Graph Representation** — users as nodes, followers as directed edges
* 🖼 **Graph Visualization** — output social network structure as an image
* 📊 **Network Analysis**

  * 👑 Most influencer user
  * ⚡ Most active user
  * 🔗 Mutual followers between multiple users
  * 💡 Follow suggestions for each user
* 🔎 **Post Search** — search by word or topic

---

## 📆 Project Phases

1. **Phase 1 — Core Engine**

   * Build the core XML engine (pure functions)
   * Independent of GUI or CLI

2. **Phase 2 — CLI**

   * Command-line interface to test engine functions
   * Example commands:

   ```bash
   xml_editor verify -i input.xml -f -o output.xml
   xml_editor json -i input.xml -o output.json
   xml_editor mini -i input.xml -o output.xml
   ```

3. **Phase 3 — GUI (Qt)**

   * Graphical interface for all features
   * Input/output file browsing, text areas, and operation buttons

4. **Phase 4 — Level 2 Features**

   * Graph representation, visualization, network analysis, post search

---

## ⚙️ Installation

### Requirements

* C++17 or newer 💻
* [Qt 6](https://www.qt.io/) for GUI (Phase 3) 🎨
* [CMake](https://cmake.org/) for building 🏗
* Optional: [Catch2](https://github.com/catchorg/Catch2) for unit testing 🧪

### Build Steps

```bash
# Clone repo
git clone https://github.com/<username>/XML_Editor_Project.git
cd XML_Editor_Project

# Create build directory
mkdir build && cd build

# Configure with CMake
cmake ..

# Build project
cmake --build .

# Run CLI version
./xml_editor_cli
```

> GUI can be launched via Qt Creator or by running the built GUI executable 🎛

---

## 📁 Folder Structure

```
Xml-analysis/
- 📂 src/
  - 🔧 core/ → XML processing engine
    - 📦 level1/ → Basic: read, format, verify, minify, compress, convert
    - 📦 level2/ → Advanced: graph, network analysis, search
  - 💻 console/ → CLI application
  - 🖼️ GUI/ → Qt GUI application
- 🧪 test/ → Unit tests
- 📄 resources/ → Sample XML files
- 🏗️ build/ → Compiled output
- ⚙️ CMakeLists.txt → Build configuration

```

---

## 💻 Usage Examples

**Minify XML**

```bash
xml_editor mini -i input.xml -o output.xml
```

**Verify and Fix XML**

```bash
xml_editor verify -i input.xml -f -o output_fixed.xml
```

**Convert XML to JSON**

```bash
xml_editor json -i input.xml -o output.json
```

**Level 2: Find Most Influencer**

```bash
xml_editor most_influencer -i input.xml
```

---

## 👥 Team & Contributions

This project was developed by a **team of 10 students**.

* Engine & Data Structures 🛠
* CLI & File Handling 📜
* GUI & Qt Interface 🎨
* Level 2 Analysis & Graph Representation 🕸

Pull requests are welcome — please create branches for features or bug fixes.

---

## 📚 References & Resources

* [Qt Documentation](https://doc.qt.io/)
* [C++17 Standard Library](https://en.cppreference.com/)
* [Catch2 Testing Framework](https://github.com/catchorg/Catch2)
* [Byte Pair Encoding](https://en.wikipedia.org/wiki/Byte_pair_encoding)

---

## 🏷 License

MIT License © 2025
