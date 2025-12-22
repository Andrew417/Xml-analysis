#include <bits/stdc++.h>
#include "level1/xml_reader.h"
#include "level1/minify.h"
#include "../level1/xml_to_json.h"
#include "tokenizer.h"
#include "parser.h"
#include "level2/graph.h"
#include "level2/UserNode.hpp"
#include "level2/xml_extractor.hpp"
#include "level2/network_analysis.h"
#include "verify.h"
#include "../src/core/level1/format.h"
#include "fix.h"
#include <vector>
#include <sstream>
#include <algorithm>
#include "../test/test_verify.cpp"
#include "../test/test_fix.cpp"

using namespace std;

int main()
{
    string fixedfile = readXmlFile("resources/data/fixed.xml");
    string Input_sample = readXmlFile("resources/data/Input_sample.xml");
    string decompress = readXmlFile("resources/data/decompress.xml");

    // // Simple DFS print function
    // void dfsPrint(NodeClass *node, int depth = 0)
    // {
    //     if (!node)
    //         return;

    //     string indent(depth * 2, ' ');
    //     cout << indent << "<" << node->getTag() << ">";

    //     if (!node->getText().empty())
    //     {
    //         cout << " [" << node->getText() << "]";
    //     }

    //     cout << endl;

    //     for (NodeClass *child : node->getChildren())
    //     {
    //         dfsPrint(child, depth + 1);
    //     }

    //     cout << indent << "</" << node->getTag() << ">" << endl;
    // }

    // // Debug function to check XML extraction
    // void debugUserExtraction(vector<UserNode *> &users)
    // {
    //     cout << "\n=== DEBUG: User Data Extraction ===" << endl;
    //     for (UserNode *user : users)
    //     {
    //         cout << "\nUser: " << user->getName() << " (ID: " << user->getId() << ")" << endl;

    //         vector<int> followers = user->getFollowers();
    //         vector<int> following = user->getFollowing();

    //         cout << "  Followers (who follows this user): ";
    //         for (int id : followers)
    //             cout << id << " ";
    //         cout << "[" << followers.size() << "]" << endl;

    //         cout << "  Following (who this user follows): ";
    //         for (int id : following)
    //             cout << id << " ";
    //         cout << "[" << following.size() << "]" << endl;

    //         vector<Post> posts = user->getPosts();
    //         cout << "  Posts: " << posts.size() << endl;
    //         for (const Post &post : posts)
    //         {
    //             cout << "    - ID: " << post.id << ", Topics: ";
    //             for (const auto& t : post.topics) cout << t << " ";
    //             cout << ", Preview: " << post.body.substr(0, 30) << "..." << endl;
    //         }
    //     }
    //     cout << "===================================" << endl;
    // }

    // // Debug function to check Graph relationships
    // void debugGraphRelationships(Graph &graph)
    // {
    //     cout << "\n=== DEBUG: Checking Graph Relationships ===" << endl;
    //     vector<UserNode *> allUsers = graph.getAllUsers();

    //     // First, print what we extracted
    //     for (UserNode *user : allUsers)
    //     {
    //         cout << "\nUser: " << user->getName() << " (ID: " << user->getId() << ")" << endl;

    //         vector<int> nodeFollowers = user->getFollowers();
    //         vector<int> nodeFollowing = user->getFollowing();

    //         cout << "  Extracted from XML:" << endl;
    //         cout << "    Followers (who follows this user): ";
    //         for (int id : nodeFollowers)
    //             cout << id << " ";
    //         cout << "[" << nodeFollowers.size() << "]" << endl;

    //         cout << "    Following (who this user follows): ";
    //         for (int id : nodeFollowing)
    //             cout << id << " ";
    //         cout << "[" << nodeFollowing.size() << "]" << endl;

    //         // What the Graph returns
    //         vector<UserNode *> graphFollowers = graph.getFollowers(user);
    //         vector<UserNode *> graphFollowing = graph.getFollowing(user);

    //         cout << "  From Graph adjacency matrix:" << endl;
    //         cout << "    Followers: ";
    //         for (UserNode *u : graphFollowers)
    //             cout << u->getId() << " ";
    //         cout << "[" << graphFollowers.size() << "]" << endl;

    //         cout << "    Following: ";
    //         for (UserNode *u : graphFollowing)
    //             cout << u->getId() << " ";
    //         cout << "[" << graphFollowing.size() << "]" << endl;
    //     }

    //     // Print adjacency matrix
    //     cout << "\nAdjacency Matrix (row follows column):" << endl;
    //     cout << "    ";
    //     for (UserNode *u : allUsers)
    //         cout << u->getId() << " ";
    //     cout << endl;

    //     for (int i = 0; i < allUsers.size(); i++)
    //     {
    //         cout << allUsers[i]->getId() << " | ";
    //         for (int j = 0; j < allUsers.size(); j++)
    //         {
    //             if (graph.hasEdge(allUsers[i], allUsers[j]))
    //             {
    //                 cout << "1 ";
    //             }
    //             else
    //             {
    //                 cout << "0 ";
    //             }
    //         }
    //         cout << endl;
    //     }

    //     cout << "=========================================" << endl;
    // }

    // // User Displaying

    // // In case of failed extraction
    // void noUsersExtracted(NodeClass *root)
    // {
    //     cout << "No users were extracted. Possible reasons:" << endl;
    //     cout << "1. XML structure doesn't match expected format" << endl;
    //     cout << "2. User nodes are not at the root level" << endl;
    //     cout << "3. XML uses different tag names" << endl;

    //     // Debug: Show what tags exist in the tree
    //     cout << endl
    //          << "Available tags in the tree:" << endl;
    //     stack<NodeClass *> debugStack;
    //     debugStack.push(root);
    //     set<string> uniqueTags;

    //     while (!debugStack.empty())
    //     {
    //         NodeClass *node = debugStack.top();
    //         debugStack.pop();

    //         uniqueTags.insert(node->getTag());

    //         for (NodeClass *child : node->getChildren())
    //         {
    //             debugStack.push(child);
    //         }
    //     }

    //     for (const string &tag : uniqueTags)
    //     {
    //         cout << "  - " << tag << endl;
    //     }
    // }

    // // Displaying extracted users
    // Graph displayExtractedUsers(vector<UserNode *> users)
    // {
    //     cout << "Successfully extracted " << users.size() << " users!" << endl;

    //     // Step 9: Create Graph from users
    //     cout << "\n===== Creating Social Network Graph =====" << endl;
    //     Graph socialNetwork(users);
    //     cout << "Graph created successfully!" << endl;
    //     cout << "Number of vertices: " << socialNetwork.getNumVertices() << endl;

    //     // Debug graph relationships
    //     debugGraphRelationships(socialNetwork);

    //     // Test basic graph functionality
    //     if (users.size())
    //     {
    //         UserNode *firstUser = users[0];
    //         cout << "\nTesting basic graph features for User " << firstUser->getId()
    //              << " (" << firstUser->getName() << "):" << endl;

    //         // Get followers and following
    //         vector<UserNode *> followers = socialNetwork.getFollowers(firstUser);
    //         vector<UserNode *> following = socialNetwork.getFollowing(firstUser);

    //         cout << "  Followers: " << followers.size() << endl;
    //         cout << "  Following: " << following.size() << endl;

    //         // Test post search
    //         cout << "\nTesting post search..." << endl;
    //         vector<Post> allPosts = socialNetwork.searchPostsByKeyword("Lorem");
    //         cout << "  Posts containing 'Lorem': " << allPosts.size() << endl;

    //         // Test topic search
    //         vector<Post> topicPosts = socialNetwork.searchPostsByTopic("sports");
    //         cout << "  Posts about 'sports': " << topicPosts.size() << endl;

    //         // Test friend suggestions from Graph class
    //         cout << "\nTesting friend suggestions from Graph class..." << endl;
    //         vector<UserNode *> suggestions = socialNetwork.suggestFriends(firstUser, 2);
    //         cout << "  Friend suggestions: " << suggestions.size() << endl;
    //     }
    //     return socialNetwork;
    // }

    // // ========== Network Analysis Test Function ==========
    // void testNetworkAnalysis(Graph &socialNetwork)
    // {
    //     cout << "\n"
    //          << string(60, '=') << endl;
    //     cout << "NETWORK ANALYSIS TESTS" << endl;
    //     cout << string(60, '=') << endl;

    //     // Create Network Analysis object
    //     NetworkAnalysis analyzer(&socialNetwork);

    //     // Test 1: Print comprehensive network analysis report
    //     cout << "\n1. COMPREHENSIVE NETWORK ANALYSIS REPORT:" << endl;
    //     analyzer.printNetworkAnalysisReport();

    //     // Test 2: Most Influential User
    //     cout << "\n2. FINDING MOST INFLUENTIAL USER:" << endl;
    //     UserNode *influential = analyzer.findMostInfluentialUser();
    //     if (influential)
    //     {
    //         cout << "   ✓ Most Influential User: " << influential->getName()
    //              << " (ID: " << influential->getId() << ")" << endl;
    //         cout << "     Followers: " << analyzer.getInDegree(influential)
    //              << " | Following: " << analyzer.getOutDegree(influential) << endl;
    //     }

    //     // Test 3: Most Active User
    //     cout << "\n3. FINDING MOST ACTIVE USER:" << endl;
    //     UserNode *active = analyzer.findMostActiveUser();
    //     if (active)
    //     {
    //         cout << "   ✓ Most Active User: " << active->getName()
    //              << " (ID: " << active->getId() << ")" << endl;
    //         cout << "     Total Connections: " << analyzer.getTotalDegree(active)
    //              << " (Followers: " << analyzer.getInDegree(active)
    //              << " + Following: " << analyzer.getOutDegree(active) << ")" << endl;
    //     }

    //     // Test 4: Top Influential Users
    //     cout << "\n4. TOP 5 INFLUENTIAL USERS:" << endl;
    //     vector<UserNode *> topInfluential = analyzer.getTopInfluentialUsers(5);
    //     for (size_t i = 0; i < topInfluential.size(); i++)
    //     {
    //         cout << "   " << (i + 1) << ". " << topInfluential[i]->getName()
    //              << " (ID: " << topInfluential[i]->getId()
    //              << ") - " << analyzer.getInDegree(topInfluential[i]) << " followers" << endl;
    //     }

    //     // Test 5: Test with specific users
    //     vector<UserNode *> allUsers = socialNetwork.getAllUsers();
    //     if (allUsers.size() >= 3)
    //     {
    //         cout << "\n5. MUTUAL FOLLOWERS ANALYSIS:" << endl;

    //         // Test mutual followers between first 3 users
    //         vector<UserNode *> testUsers = {allUsers[0], allUsers[1], allUsers[2]};
    //         vector<UserNode *> mutualFollowers = analyzer.findMutualFollowersForNUsers(testUsers);

    //         cout << "   Mutual followers between users ";
    //         for (size_t i = 0; i < testUsers.size(); i++)
    //         {
    //             cout << testUsers[i]->getName() << " (ID: " << testUsers[i]->getId() << ")";
    //             if (i < testUsers.size() - 1)
    //                 cout << ", ";
    //         }
    //         cout << ":" << endl;
    //         cout << "   Found " << mutualFollowers.size() << " mutual follower(s)" << endl;

    //         if (!mutualFollowers.empty())
    //         {
    //             cout << "   Mutual followers: ";
    //             for (size_t i = 0; i < mutualFollowers.size(); i++)
    //             {
    //                 cout << mutualFollowers[i]->getName() << " (ID: " << mutualFollowers[i]->getId() << ")";
    //                 if (i < mutualFollowers.size() - 1)
    //                     cout << ", ";
    //             }
    //             cout << endl;
    //         }

    //         // Test mutual followers between two specific users
    //         cout << "\n6. MUTUAL FOLLOWERS BETWEEN TWO USERS:" << endl;
    //         vector<UserNode *> mutualTwoUsers = analyzer.getMutualFollowers(testUsers[0], testUsers[1]);
    //         cout << "   Mutual followers between " << testUsers[0]->getName()
    //              << " and " << testUsers[1]->getName() << ": " << mutualTwoUsers.size() << endl;
    //     }

    //     // Test 6: User-specific analysis
    //     if (!allUsers.empty())
    //     {
    //         cout << "\n7. USER-SPECIFIC ANALYSIS:" << endl;
    //         for (size_t i = 0; i < min((size_t)3, allUsers.size()); i++)
    //         {
    //             UserNode *currentUser = allUsers[i];
    //             cout << "\n=== USER ANALYSIS: " << currentUser->getName() << " ===" << endl;
    //             cout << "User ID: " << currentUser->getId() << endl;
    //             cout << "Followers: " << analyzer.getInDegree(currentUser) << endl;
    //             cout << "Following: " << analyzer.getOutDegree(currentUser) << endl;
    //             cout << "Total connections: " << analyzer.getTotalDegree(currentUser) << endl;

    //             // Get suggestions for this user
    //             vector<UserNode *> suggestions = analyzer.suggestUsersToFollow(currentUser);
    //             cout << "Suggested users to follow: " << suggestions.size() << endl;

    //             if (!suggestions.empty())
    //             {
    //                 cout << "Top suggestions:" << endl;
    //                 int displayCount = min(5, (int)suggestions.size());
    //                 for (int j = 0; j < displayCount; j++)
    //                 {
    //                     cout << "  " << (j + 1) << ". " << suggestions[j]->getName()
    //                          << " (ID: " << suggestions[j]->getId() << ")" << endl;
    //                 }
    //             }

    //             // Get BFS suggestions
    //             vector<UserNode *> bfsSuggestions = analyzer.suggestFriends(currentUser, 2);
    //             cout << "Friend suggestions (BFS-based, depth 2): "
    //                  << bfsSuggestions.size() << " users" << endl;
    //             cout << "=============================" << endl;
    //         }
    //     }

    //     // Test 7: Find mutual followers by IDs
    //     if (allUsers.size() >= 3)
    //     {
    //         cout << "\n8. MUTUAL FOLLOWERS BY USER IDS:" << endl;
    //         vector<int> userIds;
    //         for (size_t i = 0; i < min((size_t)3, allUsers.size()); i++)
    //         {
    //             userIds.push_back(allUsers[i]->getId());
    //         }

    //         vector<UserNode *> mutualByIds = analyzer.findMutualFollowersForNUserIds(userIds);
    //         cout << "   Mutual followers between users with IDs ";
    //         for (size_t i = 0; i < userIds.size(); i++)
    //         {
    //             cout << userIds[i];
    //             if (i < userIds.size() - 1)
    //                 cout << ", ";
    //         }
    //         cout << ": " << mutualByIds.size() << " user(s)" << endl;
    //     }

    //     // Test 8: Top Active Users
    //     cout << "\n9. TOP 5 ACTIVE USERS:" << endl;
    //     vector<UserNode *> topActive = analyzer.getTopActiveUsers(5);
    //     for (size_t i = 0; i < topActive.size(); i++)
    //     {
    //         cout << "   " << (i + 1) << ". " << topActive[i]->getName()
    //              << " (ID: " << topActive[i]->getId()
    //              << ") - " << analyzer.getTotalDegree(topActive[i]) << " total connections" << endl;
    //     }

    //     cout << "\n"
    //          << string(60, '=') << endl;
    //     cout << "NETWORK ANALYSIS TESTS COMPLETED" << endl;
    //     cout << string(60, '=') << endl;
    // }

    // // === Cleanup ===
    // void cleanUp(Parser parser, NodeClass *root, vector<UserNode *> users)
    // {
    //     cout << "\n===== Cleanup =====" << endl;
    //     parser.deleteTree(root);
    //     cleanupUsers(users);

    //     cout << "Cleanup complete. Program finished successfully!" << endl;
    // }

    // // ========== Main Function ==========

    // int main()
    // {
    //     cout << "=== Social Network XML Processor ===" << endl;
    //     cout << "=====================================" << endl;

    //     // Step 1: Read the XML file
    //     string inputFile = readXmlFile("resources/data/input_sample.xml");
    //     string outputFile = "resources/data/Minified_output.xml";
    //     // string minfied_file = minifyXMLFile("resources/data/input_sample.xml", outputFile);
    //     // cout << "Minified XML saved to: " << minfied_file << endl;

    //     // === Test Minifier ===

    //     // ===============================================

    //     // ifstream file("test/TokenizerTest/Samples/xml_sample_2.xml");
    //     // stringstream buffer;

    //     // buffer << file.rdbuf(); // read whole file
    //     // string inputFile = buffer.str();

    //     // === Tokenizer Test ===

    //     // Tokenizer *sample1 = new Tokenizer(inputFile);
    //     // vector<Token> tokens = sample1->getOutputVector();
    //     cout << "File size: " << inputFile.length() << " characters" << endl;
    //     cout << endl;

    //     // Step 3: Tokenize
    //     Tokenizer tokenizer(inputFile);
    //     vector<Token> tokens = tokenizer.getOutputVector();

    //     // Optional: print tokens for debugging
    //     // cout << "---- Tokens ----" << endl;
    //     // tokenizer.print();
    //     // cout << endl;

    //     Parser parser(tokens); // 3) Parse into tree
    //     NodeClass *root = parser.parse();
    //     if (root)
    //         cout << "Root tag: " << root->getTag() << endl;

    //     cout << "---- DFS Tree ----" << endl;
    //     // dfsPrint(root); // 4) DFS Print the tree

    //     cout << "\n\n---- JSON Output ----\n";
    //     std::string jsonOutputFile = "resources/data/Output.json";

    //     xmlToJsonWrapper(inputFile, jsonOutputFile);

    //     // ===== ADD YOUR VERIFICATION HERE =====
    //     // This is non-intrusive - added at the end
    //     cout << "\n========================================" << endl;
    //     cout << "XML Verification Check" << endl;
    //     cout << "========================================" << endl;

    //     // Re-use the tokens already generated
    //     XMLChecker checker(tokens, inputFile);
    //     bool isValid = checker.verify();
    //     cout << checker.getFixedContent();
    //     // ======================================
    //     cout << "Number of tokens: " << tokens.size() << endl;

    //     // Step 6: Extract users from the tree
    //     cout << "\n===== Extracting Users =====" << endl;
    //     vector<UserNode *> users = extractUsersFromTree(root);

    //     // Step 7: Debug user extraction
    //     debugUserExtraction(users);

    //     // === Step 8: Display extracted users ===
    //     cout << "\n===== Extracted User Information =====" << endl;

    //     if (!users.empty())
    //     {
    //         Graph socialNetwork = displayExtractedUsers(users);
    //         testNetworkAnalysis(socialNetwork);
    //     }
    //     else
    //         noUsersExtracted(root);

    //     // Step 9: Cleanup
    //     cleanUp(parser, root, users);

    return 0;
}