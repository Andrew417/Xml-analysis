

# 📝 XML Editor & Social Network Analyzer

![Project Banner](docs/screenshots/banner.png) <!-- optional banner image -->

---


## How to Work on the Project without Qt by Installing CMake 

1. **Download CMake:**

   * Download the Windows version from this [link](https://github.com/Kitware/CMake/releases/download/v4.2.0/cmake-4.2.0-windows-x86_64.zip).

2. **Extract the Files:**

   * Extract the downloaded ZIP file.
   * Navigate to the `cmake-4.2.0-windows-x86_64\bin` folder.
   * Copy the full path of the `bin` folder.

---

#### Adding CMake to the Environment Variables

1. **Open Environment Variables:**

   * Press the **Windows key** and search for **Environment Variables**, then press Enter.
   * Click the **Environment Variables** button.

2. **Edit System Path:**

   * In the **System Variables** section (lower box), find and double-click **Path**.
   * Click **New** and paste the path you copied from the CMake `bin` folder.
   * Press **OK** three times to close all windows.

3. **Restart the Computer** to apply the changes.

4. **Troubleshooting:**

   * If CMake is still not recognized in the terminal, contact Andrew for help.

---

**Video Tutorial:** [Watch Here](https://youtu.be/8_X5Iq9niDE?si=agvw_-Sx3Xf4WoM2)

---


## How to Work on the Project with Qt

1. **Download Qt:**

   * Go to [Qt Downloads](https://www.qt.io/download-qt-installer-oss) and download the installer using your college email.

2. **Install VS Code Extensions:**

   * Install the following Qt-related extensions:

     * Qt Extension Pack
     * Qt Core
     * Qt C++
     * Qt QML
     * Qt UI

3. **Check Debugger Path:**

   * Make sure the `miDebuggerPath` in `launch.json` points to the correct Qt debugger executable.

4. **Configure and Build the Project:**

   * Press `Ctrl + Shift + P` and follow these steps:

     1. **CMake: Select a Kit**

        * Choose `Qt-6.10.1-mingw_64 Kit` (toolchain file: `C:\Qt\6.10.1\mingw_64\lib\cmake\Qt6\qt.toolchain.cmake`).
     2. **CMake: Configure**
     3. **CMake: Build**

5. **Run the Project:**

   * Press `Ctrl + F5` to build and run the default configuration (Engine).

---

### Note: Running GUI or CLI

* To run the GUI or CLI version:

  1. Press `Ctrl + Shift + P`
  2. Select **Tasks → Run Task**
  3. Choose the task you want (GUI or CLI)

> This is required because the Engine is configured as the default run target.

---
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
