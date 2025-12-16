#include <bits/stdc++.h>
#include "level1/xml_reader.h"
#include "level1/minify.h"
#include "tokenizer.h"
#include "parser.h"
#include "level2/graph.h"
#include "level2/UserNode.hpp"
#include "level2/xml_extractor.hpp"
#include <vector>
#include <sstream>
#include <algorithm>

using namespace std;

// Simple DFS print function (if test_tree.cpp is removed)
void dfsPrint(NodeClass* node, int depth = 0) {
    if (!node) return;
    
    string indent(depth * 2, ' ');
    cout << indent << "<" << node->getTag() << ">";
    
    if (!node->getText().empty()) {
        cout << " [" << node->getText() << "]";
    }
    
    cout << endl;
    
    for (NodeClass* child : node->getChildren()) {
        dfsPrint(child, depth + 1);
    }
    
    cout << indent << "</" << node->getTag() << ">" << endl;
}

// ========== Main Function ==========

int main() {
    cout << "=== Social Network XML Processor ===" << endl;
    cout << "=====================================" << endl;
    
    // Step 1: Read the XML file
    string inputFile = readXmlFile("resources/data/input_sample.xml");
    if (inputFile.empty()) {
        cerr << "Error: Could not read XML file!" << endl;
        return 1;
    }
    
    cout << "Successfully read XML file." << endl;
    cout << "File size: " << inputFile.length() << " characters" << endl << endl;
    
    // Step 2: Minify the XML (optional)
    string outputFile = "resources/data/Minified_output.xml";
    string minified_file = minifyXMLFile("resources/data/input_sample.xml", outputFile);
    cout << "Minified XML saved to: " << minified_file << endl << endl;
    
    // Step 3: Tokenize
    Tokenizer tokenizer(inputFile);
    vector<Token> tokens = tokenizer.getOutputVector();
    
    cout << "Tokenization complete." << endl;
    cout << "Number of tokens: " << tokens.size() << endl;
    
    // Optional: Print first 10 tokens for verification
    cout << "First 10 tokens:" << endl;
    for (int i = 0; i < min(10, (int)tokens.size()); i++) {
        tokens[i].print();
    }
    cout << endl;
    
    // Step 4: Parse into tree
    Parser parser(tokens);
    NodeClass* root = parser.parse();
    
    if (!root) {
        cerr << "Error: Parsing failed!" << endl;
        return 1;
    }
    
    cout << "Parsing successful!" << endl;
    cout << "Root tag: " << root->getTag() << endl;
    
    // Step 5: Display tree structure
    cout << endl << "===== XML Tree Structure =====" << endl;
    dfsPrint(root);
    cout << endl;
    
    // Step 6: Extract users from the tree
    cout << "===== Extracting Users =====" << endl;
    vector<UserNode*> users = extractUsersFromTree(root);
    
    // Step 7: Display extracted users
    cout << endl << "===== Extracted User Information =====" << endl;
    if (users.empty()) {
        cout << "No users were extracted. Possible reasons:" << endl;
        cout << "1. XML structure doesn't match expected format" << endl;
        cout << "2. User nodes are not at the root level" << endl;
        cout << "3. XML uses different tag names" << endl;
        
        // Debug: Show what tags exist in the tree
        cout << endl << "Available tags in the tree:" << endl;
        stack<NodeClass*> debugStack;
        debugStack.push(root);
        set<string> uniqueTags;
        
        while (!debugStack.empty()) {
            NodeClass* node = debugStack.top();
            debugStack.pop();
            
            uniqueTags.insert(node->getTag());
            
            for (NodeClass* child : node->getChildren()) {
                debugStack.push(child);
            }
        }
        
        for (const string& tag : uniqueTags) {
            cout << "  - " << tag << endl;
        }
    } else {
        cout << "Successfully extracted " << users.size() << " users!" << endl << endl;
        
        // Display each user's information
        for (UserNode* user : users) {
            cout << "--- User " << user->getId() << " ---" << endl;
            user->printUserInfo();
            
            // Display posts if any
            vector<Post> posts = user->getPosts();
            if (!posts.empty()) {
                cout << "  Posts:" << endl;
                for (const Post& post : posts) {
                    cout << "    - ID: " << post.id << ", Topic: " << post.topic 
                         << ", Preview: " << post.body.substr(0, 30) 
                         << (post.body.length() > 30 ? "..." : "") << endl;
                }
            }
            cout << endl;
        }
        
        // Step 8: Create Graph from users (if you want to test the graph)
        cout << "===== Creating Social Network Graph =====" << endl;
        if (!users.empty()) {
            Graph socialNetwork(users);
            cout << "Graph created successfully!" << endl;
            cout << "Number of vertices: " << socialNetwork.getNumVertices() << endl;
            
            // Test graph functionality
            if (users.size() > 0) {
                UserNode* firstUser = users[0];
                cout << "\nTesting graph features for User " << firstUser->getId() 
                     << " (" << firstUser->getName() << "):" << endl;
                
                // Get followers and following
                vector<UserNode*> followers = socialNetwork.getFollowers(firstUser);
                vector<UserNode*> following = socialNetwork.getFollowing(firstUser);
                
                cout << "  Followers: " << followers.size() << endl;
                cout << "  Following: " << following.size() << endl;
                
                // Test post search
                cout << "\nTesting post search..." << endl;
                vector<Post> allPosts = socialNetwork.searchPostsByKeyword("technology");
                cout << "  Posts containing 'technology': " << allPosts.size() << endl;
                
                // Test friend suggestions
                cout << "\nTesting friend suggestions..." << endl;
                vector<UserNode*> suggestions = socialNetwork.suggestFriends(firstUser, 2);
                cout << "  Friend suggestions: " << suggestions.size() << endl;
            }
            
            // Print graph structure
            cout << "\nGraph adjacency matrix:" << endl;
            socialNetwork.printGraph();
        }
        
        // Clean up users (graph will still reference them)
        // Note: If graph is using the same UserNode objects, don't delete them here
        // cleanupUsers(users);
    }
    
    // Step 9: Cleanup
    cout << endl << "===== Cleanup =====" << endl;
    parser.deleteTree(root);
    
    if (!users.empty()) {
        // Only delete users if graph is not using them
        // If graph was created with users, graph will manage them
        cleanupUsers(users);
    }
    
    cout << "Cleanup complete. Program finished successfully!" << endl;
    
    return 0;
}