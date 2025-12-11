#include "CLI.h"
#include "minify.h"
#include "xml_to_json.h"
#include "compression.h"
#include "..\src\core\level1\format.h"
#include "verify.h"
#include "tokenizer.h"
#include "parser.h"
#include "fix.h"
#include <fstream>

using namespace std;

string readFile(const string& filename) {
    ifstream file(filename);
    return string((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
}

bool writeFile(const string& filename, const string& content) {
    ofstream file(filename);
    file << content;
    return file.good();
}

CLIManager::CLIManager() {
    // operations["mini"] = [](string& input, string& output, bool fix) {
    //     // result = minifyXMLFile(input, output);
    //     if (result) cout << "Minification completed successfully.\n";
    //     else cout << "Minification failed.\n";
    //     return result;
    // };
    
    // operations["format"] = [](string& input, string& output, bool fix) {
    //     string content = readFile(input);
    //     string formatted = XmlFormatter::formatXmlString(content, 4);
    //     bool result = writeFile(output, formatted);
    //     if (result) cout << "Formatting completed successfully.\n";
    //     else cout << "Formatting failed.\n";
    //     return result;
    // };
    
    operations["verify"] = [](string& input, string& output, bool fix) {
        string content = readFile(input);
        Tokenizer tokenizer(content);
        vector<Token> tokens = tokenizer.getOutputVector();
        XMLChecker checker(tokens, content);
        
        bool isValid = checker.verify();
        
        if (!isValid && fix) {
            XMLFixer::fix(checker);
            content = checker.getFixedContent();
            cout << "XML fixed and saved.\n";
        } else if (isValid) {
            cout << "XML is valid.\n";
        } else {
            cout << "XML has errors.\n";
        }
        
        return writeFile(output, content);
    };
    
    operations["json"] = [](string& input, string& output, bool fix) {
        string content = readFile(input);
        xmlToJsonWrapper(content, output);
        cout << "JSON conversion completed.\n";
        return true;
    };
    
    operations["compress"] = [](string& input, string& output, bool fix) {
        Compression::store(input, output);
        cout << "Compression completed.\n";
        return true;
    };
    
    operations["decompress"] = [](string& input, string& output, bool fix) {
        Compression::load(input, output);
        cout << "Decompression completed.\n";
        return true;
    };
}

int CLIManager::execute(int argc, char* argv[]) {
    if (argc != 6 && !(argc == 7 && string(argv[1]) == "verify" && string(argv[6]) == "-f")) {
        return 1;
    }
    
    string operation = argv[1];
    string inputFile, outputFile;
    bool fix = false;
    
    if (argc == 7) { // verify with -f
        inputFile = argv[3];
        outputFile = argv[5];
        fix = true;
    } else { // normal operations
        inputFile = argv[3];
        outputFile = argv[5];
    }
    
    auto it = operations.find(operation);
    if (it == operations.end()) {
        return 1;
    }
    
    return it->second(inputFile, outputFile, fix) ? 0 : 1;
}