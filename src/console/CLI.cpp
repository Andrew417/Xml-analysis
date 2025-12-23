#include "CLI.h"
#include "minify.h"
#include "xml_to_json.h"
#include "compression.h"
#include "..\src\core\level1\format.h"
#include "verify.h"
#include "tokenizer.h"
#include "parser.h"
#include "fix.h"

// level 2 stuff
#include "graph.h"
#include "network_analysis.h"
#include "UserNode.hpp"
#include "xml_extractor.hpp"

#include <fstream>
#include <iostream>
#include <vector>
#include <sstream>
#include <cstdlib>

using namespace std;

string readFile(const string &filename)
{
    ifstream file(filename);
    if (!file.is_open())
        return "";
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
    // if no path provided, assume it's in the data folder
    if (!inputfile.empty() && inputfile.find_first_of("/\\:") == string::npos)
        inputfile = "resources/data/" + inputfile;

    if (!outfile.empty() && outfile.find_first_of("/\\:") == string::npos)
        outfile = "resources/data/" + outfile;
}

string getArg(int argc, char *argv[], const string &flag)
{
    for (int i = 0; i < argc - 1; ++i)
    {
        if (string(argv[i]) == flag)
        {
            return string(argv[i + 1]);
        }
    }
    return "";
}

bool hasFlag(int argc, char *argv[], const string &flag)
{
    for (int i = 0; i < argc; ++i)
    {
        if (string(argv[i]) == flag)
            return true;
    }
    return false;
}

// basicly split by comma
vector<int> parseIds(const string &idString)
{
    vector<int> ids;
    stringstream ss(idString);
    string item;
    while (getline(ss, item, ','))
    {
        try
        {
            ids.push_back(stoi(item));
        }
        catch (...)
        {
        }
    }
    return ids;
}

Graph *buildGraphFromFile(const string &filename)
{
    string content = readFile(filename);
    if (content.empty())
    {
        cerr << "Error: Could not read file " << filename << endl;
        return nullptr;
    }

    Tokenizer tokenizer(content);
    vector<Token> tokens = tokenizer.getOutputVector();

    // parse tree
    Parser parser(tokens);
    NodeClass *root = parser.parse();

    if (!root)
    {
        cerr << "Error: XML Parsing failed." << endl;
        return nullptr;
    }

    // convert nodes to user
    vector<UserNode *> users = getUsersFromXML(root);

    parser.deleteTree(root);

    if (users.empty())
    {
        cerr << "Error: No users extracted from file." << endl;
        return nullptr;
    }

    // build graph
    return new Graph(users);
}

CLIManager::CLIManager()
{
    // level 1 cmds

    operations["mini"] = [](int argc, char *argv[])
    {
        string input = getArg(argc, argv, "-i");
        string output = getArg(argc, argv, "-o");
        if (input.empty() || output.empty())
            return 1;

        addPath(input, output);
        bool result = minifyXMLFile(input, output);

        if (result)
            cout << "Minification completed successfully.\n";
        else
            cout << "Minification failed.\n";

        return result ? 0 : 1;
    };

    operations["format"] = [](int argc, char *argv[])
    {
        string input = getArg(argc, argv, "-i");
        string output = getArg(argc, argv, "-o");
        if (input.empty() || output.empty())
            return 1;

        addPath(input, output);
        string content = readFile(input);
        if (content.empty())
            return 1;

        string formatted = XmlFormatter::formatXmlString(content, 4);
        bool result = writeFile(output, formatted);

        if (result)
            cout << "Formatting completed successfully.\n";
        return result ? 0 : 1;
    };

    operations["verify"] = [](int argc, char *argv[])
    {
        string input = getArg(argc, argv, "-i");
        string output = getArg(argc, argv, "-o");
        bool fix = hasFlag(argc, argv, "-f");

        if (input.empty())
            return 1;

        // making sure input path is good
        string dummy = "";
        addPath(input, dummy);
        if (!output.empty())
        {
            string temp = "";
            addPath(temp, output);
        }

        string content = readFile(input);
        if (content.empty())
            return 1;

        Tokenizer tokenizer(content);
        vector<Token> tokens = tokenizer.getOutputVector();
        XMLChecker checker(tokens, content);

        bool isValid = checker.verify();

        if (fix)
        {
            XMLFixer::fix(checker);
            string fixed = checker.getFixedContent();

            // autoname output file
            if (output.empty())
            {
                size_t pos = input.find_last_of("/\\");
                string base = (pos == string::npos) ? input : input.substr(pos + 1);

                // removing extra .xml
                size_t extPos = base.find_last_of('.');
                if (extPos != string::npos)
                {
                    base = base.substr(0, extPos);
                }

                output = "resources/data/" + base + ".fixed.xml";
            }

            bool ok = writeFile(output, fixed);
            if (ok)
                cout << "Fixed XML saved to: " << output << endl;
            return ok ? 0 : 1;
        }

        if (isValid)
            cout << "XML is valid.\n";
        else
            cout << "XML has errors.\n";

        // save og content to output if ok
        if (!output.empty())
            writeFile(output, content);

        return isValid ? 0 : 1;
    };

    operations["json"] = [](int argc, char *argv[])
    {
        string input = getArg(argc, argv, "-i");
        string output = getArg(argc, argv, "-o");
        if (input.empty() || output.empty())
            return 1;

        addPath(input, output);
        string json = xmlToJsonWrapper(input, output);

        if (!json.empty())
            cout << "JSON conversion completed.\n";
        return !json.empty() ? 0 : 1;
    };

    operations["compress"] = [](int argc, char *argv[])
    {
        string input = getArg(argc, argv, "-i");
        string output = getArg(argc, argv, "-o");
        if (input.empty() || output.empty())
            return 1;

        addPath(input, output);
        Compression::store(input, output);
        cout << "Compression completed.\n";
        return 0;
    };

    operations["decompress"] = [](int argc, char *argv[])
    {
        string input = getArg(argc, argv, "-i");
        string output = getArg(argc, argv, "-o");
        if (input.empty() || output.empty())
            return 1;

        addPath(input, output);
        Compression::load(input, output);
        cout << "Decompression completed.\n";
        return 0;
    };

    // level 2 cmds

    operations["most_active"] = [](int argc, char *argv[])
    {
        string input = getArg(argc, argv, "-i");
        if (input.empty())
        {
            cout << "Usage: most_active -i <input_file>\n";
            return 1;
        }

        string dummy = "";
        addPath(input, dummy);

        Graph *graph = buildGraphFromFile(input);
        if (!graph)
            return 1;

        NetworkAnalysis analysis(graph);
        UserNode *user = analysis.findMostActiveUser();

        if (user)
        {
            cout << "Most Active User:\n";
            cout << "  Name: " << user->getName() << "\n";
            cout << "  ID: " << user->getId() << "\n";
            cout << "  Connections: " << analysis.getTotalDegree(user) << "\n";
        }
        else
        {
            cout << "No users found.\n";
        }

        delete graph;
        return 0;
    };

    operations["most_influencer"] = [](int argc, char *argv[])
    {
        string input = getArg(argc, argv, "-i");
        if (input.empty())
        {
            cout << "Usage: most_influencer -i <input_file>\n";
            return 1;
        }

        string dummy = "";
        addPath(input, dummy);

        Graph *graph = buildGraphFromFile(input);
        if (!graph)
            return 1;

        NetworkAnalysis analysis(graph);
        UserNode *user = analysis.findMostInfluentialUser();

        if (user)
        {
            cout << "Most Influential User:\n";
            cout << "  Name: " << user->getName() << "\n";
            cout << "  ID: " << user->getId() << "\n";
            cout << "  Followers: " << analysis.getInDegree(user) << "\n";
        }
        else
        {
            cout << "No users found.\n";
        }

        delete graph;
        return 0;
    };

    operations["mutual"] = [](int argc, char *argv[])
    {
        string input = getArg(argc, argv, "-i");
        string idsStr = getArg(argc, argv, "-ids");

        if (input.empty() || idsStr.empty())
        {
            cout << "Usage: mutual -i <file> -ids <id1,id2...>\n";
            return 1;
        }

        string dummy = "";
        addPath(input, dummy);
        vector<int> ids = parseIds(idsStr);

        if (ids.size() < 2)
        {
            cout << "Error: Need at least two IDs to find mutual followers.\n";
            return 1;
        }

        Graph *graph = buildGraphFromFile(input);
        if (!graph)
            return 1;

        NetworkAnalysis analysis(graph);
        vector<UserNode *> mutuals = analysis.findMutualFollowersForNUserIds(ids);

        cout << "Mutual Followers for IDs (" << idsStr << "):\n";
        if (mutuals.empty())
        {
            cout << "  No mutual followers found.\n";
        }
        else
        {
            for (const auto &u : mutuals)
            {
                cout << "  - " << u->getName() << " (ID: " << u->getId() << ")\n";
            }
        }

        delete graph;
        return 0;
    };

    operations["suggest"] = [](int argc, char *argv[])
    {
        string input = getArg(argc, argv, "-i");
        string idStr = getArg(argc, argv, "-id");

        if (input.empty() || idStr.empty())
        {
            cout << "Usage: suggest -i <file> -id <id>\n";
            return 1;
        }

        string dummy = "";
        addPath(input, dummy);
        int id = stoi(idStr);

        Graph *graph = buildGraphFromFile(input);
        if (!graph)
            return 1;

        NetworkAnalysis analysis(graph);
        // suggests friends of friends
        vector<UserNode *> suggestions = analysis.suggestUsersToFollowById(id);

        cout << "Suggestions for User ID " << id << ":\n";
        if (suggestions.empty())
        {
            cout << "  No suggestions available.\n";
        }
        else
        {
            for (const auto &u : suggestions)
            {
                cout << "  - " << u->getName() << " (ID: " << u->getId() << ")\n";
            }
        }

        delete graph;
        return 0;
    };

    operations["search"] = [](int argc, char *argv[])
    {
        string input = getArg(argc, argv, "-i");
        string word = getArg(argc, argv, "-w");
        string topic = getArg(argc, argv, "-t");

        if (input.empty())
        {
            cout << "Usage: search -i <file> [-w <word> | -t <topic>]\n";
            return 1;
        }

        string dummy = "";
        addPath(input, dummy);
        Graph *graph = buildGraphFromFile(input);
        if (!graph)
            return 1;

        vector<Post> results;

        if (!word.empty())
        {
            cout << "Searching posts with word: '" << word << "'...\n";
            results = graph->searchPostsByKeyword(word);
        }
        else if (!topic.empty())
        {
            cout << "Searching posts with topic: '" << topic << "'...\n";
            results = graph->searchPostsByTopic(topic);
        }
        else
        {
            cout << "Error: Specify a word (-w) or topic (-t).\n";
            delete graph;
            return 1;
        }

        if (results.empty())
        {
            cout << "  No posts found.\n";
        }
        else
        {
            for (const auto &post : results)
            {
                cout << "  Found Post:\n";
                cout << "    " << post.body << "\n";
                if (!post.topics.empty())
                {
                    cout << "   [Topics: ";
                    for (size_t i = 0; i < post.topics.size(); ++i)
                    {
                        cout << post.topics[i];
                        if (i < post.topics.size() - 1)
                            cout << ", ";
                    }
                    cout << "]\n";
                }
                cout << "   ------------------\n";
            }
        }

        delete graph;
        return 0;
    };

    // draw command: render graph to image using Graphviz (dot)
    operations["draw"] = [](int argc, char *argv[])
    {
        string input = getArg(argc, argv, "-i");
        string output = getArg(argc, argv, "-o");
        if (input.empty() || output.empty())
        {
            cout << "Usage: draw -i <input_file.xml> -o <output_file.jpg>\n";
            return 1;
        }

        addPath(input, output);

        Graph *graph = buildGraphFromFile(input);
        if (!graph)
            return 1;

        bool ok = graph->draw(output);
        if (!ok)
        {
            cerr << "Error: Failed to generate graph image. Ensure Graphviz 'dot' is installed and on PATH." << endl;
            delete graph;
            return 1;
        }

        cout << "Graph image saved to: " << output << endl;
        delete graph;
        return 0;
    };
}

int CLIManager::execute(int argc, char *argv[])
{
    if (argc < 2)
    {
        cout << "No command provided.\n";
        return 1;
    }

    string operation = argv[1];
    auto it = operations.find(operation);

    if (it == operations.end())
    {
        cout << "Unknown command: " << operation << "\n";
        return 1;
    }

    return it->second(argc, argv);
}