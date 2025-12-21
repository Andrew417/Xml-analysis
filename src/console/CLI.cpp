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

string readFile(const string &filename)
{
    ifstream file(filename);
    return string((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
}

bool writeFile(const string &filename, const string &content)
{
    ofstream file(filename);
    file << content;
    return file.good();
}

void addPath(string &inputfile, string &outfile)
{
    // If user provided only filenames (no path or drive), default to resources/data/
    if (inputfile.find_first_of("/\\:") == string::npos)
    {
        inputfile = "resources/data/" + inputfile;
    }
    if (outfile.find_first_of("/\\:") == string::npos)
    {
        outfile = "resources/data/" + outfile;
    }
}

CLIManager::CLIManager()
{
    operations["mini"] = [](string &input, string &output, bool fix)
    {
        bool result = minifyXMLFile(input, output);
        if (result)
            cout << "Minification completed successfully.\n";
        else
            cout << "Minification failed.\n";
        return result;
    };

    operations["format"] = [](string &input, string &output, bool fix)
    {
        string content = readFile(input);
        string formatted = XmlFormatter::formatXmlString(content, 4);
        bool result = writeFile(output, formatted);
        if (result)
            cout << "Formatting completed successfully.\n";
        else
            cout << "Formatting failed.\n";
        return result;
    };

    operations["verify"] = [](string &input, string &output, bool fix)
    {
        // Read input file
        ifstream in(input);
        if (!in.is_open())
        {
            cerr << "Error: cannot open input file: " << input << endl;
            return false;
        }
        string content((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
        in.close();

        Tokenizer tokenizer(content);
        vector<Token> tokens = tokenizer.getOutputVector();
        XMLChecker checker(tokens, content);

        bool isValid = checker.verify();
        // If fix requested, produce fixed content and write to output
        if (fix)
        {
            XMLFixer::fix(checker);
            string fixed = checker.getFixedContent();

            string outPath = output;
            if (outPath.empty())
            {
                // create default output in resources/data using input base name
                size_t pos = input.find_last_of("/\\");
                string base = (pos == string::npos) ? input : input.substr(pos + 1);
                outPath = string("resources/data/") + base + string(".fixed.xml");
            }

            bool ok = writeFile(outPath, fixed);
            if (ok)
                cout << "Fixed XML saved to: " << outPath << endl;
            else
                cerr << "Failed to save fixed XML to: " << outPath << endl;
            return ok;
        }

        // If not fixing and output provided, write the original content to output
        if (!output.empty())
            return writeFile(output, content);

        // If not fixing and no output specified, just return success (report already printed)
        return true;
    };

    operations["json"] = [](string &input, string &output, bool fix)
    {
        // Call wrapper with file paths (wrapper reads the input file itself)
        string json = xmlToJsonWrapper(input, output);
        if (json.empty())
        {
            cerr << "JSON conversion failed (could not read/parse input)." << endl;
            return false;
        }
        cout << "JSON conversion completed. Output: " << output << endl;
        return true;
    };

    operations["compress"] = [](string &input, string &output, bool fix)
    {
        addPath(input, output);
        Compression::store(input, output);
        // Report only compressed file size
        ifstream fin(output, ios::binary | ios::ate);
        if (fin.is_open())
        {
            auto size = fin.tellg();
            fin.close();
            cout << "compressed file size is " << size << "\n";
            return true;
        }
        else
        {
            cerr << "compressed file not found: " << output << endl;
            return false;
        }
    };

    operations["decompress"] = [](string &input, string &output, bool fix)
    {
        addPath(input, output);
        Compression::load(input, output);
        // Report only decompressed file size
        ifstream fin(output, ios::binary | ios::ate);
        if (fin.is_open())
        {
            auto size = fin.tellg();
            fin.close();
            cout << "decompressed file size is " << size << "\n";
            return true;
        }
        else
        {
            cerr << "decompressed file not found: " << output << endl;
            return false;
        }
    };
}

int CLIManager::execute(int argc, char *argv[])
{
    // Flexible argument parsing: -i <input> [-o <output>] [-f]
    if (argc < 2)
        return 1;

    string operation = argv[1];
    string inputFile, outputFile;
    bool fix = false;

    for (int i = 2; i < argc; ++i)
    {
        string a = argv[i];
        if (a == "-i" && i + 1 < argc)
            inputFile = argv[++i];
        else if (a == "-o" && i + 1 < argc)
            outputFile = argv[++i];
        else if (a == "-f")
            fix = true;
    }

    // If user provided only filenames (no path or drive), default to resources/data/
    if (!inputFile.empty() && inputFile.find_first_of("/\\:") == string::npos)
        inputFile = "resources/data/" + inputFile;
    if (!outputFile.empty() && outputFile.find_first_of("/\\:") == string::npos)
        outputFile = "resources/data/" + outputFile;

    auto it = operations.find(operation);
    if (it == operations.end())
    {
        return 1;
    }

    return it->second(inputFile, outputFile, fix) ? 0 : 1;
}