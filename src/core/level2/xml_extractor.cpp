#include "../parser.h"
#include "UserNode.hpp"
#include "xml_extractor.hpp"
#include <vector>
#include <sstream>
#include <algorithm>

// Helper function to split comma-separated string into vector of integers
std::vector<int> splitToInt(const std::string& str) {
    std::vector<int> result;
    std::stringstream ss(str);
    std::string item;
    
    while (std::getline(ss, item, ',')) {
        // Remove whitespace
        item.erase(std::remove_if(item.begin(), item.end(), ::isspace), item.end());
        if (!item.empty()) {
            result.push_back(std::stoi(item));
        }
    }
    
    return result;
}

// DFS function to extract users from XML tree
std::vector<UserNode*> extractUsersFromTree(NodeClass* root) {
    std::vector<UserNode*> users;
    
    if (!root) {
        return users;
    }
    
    // DFS traversal stack
    std::stack<NodeClass*> nodeStack;
    nodeStack.push(root);
    
    while (!nodeStack.empty()) {
        NodeClass* currentNode = nodeStack.top();
        nodeStack.pop();
        
        // Check if this node represents a user
        if (currentNode->getTag() == "user") {
            // Create a new UserNode
            UserNode* user = nullptr;
            int userId = 0;
            std::string userName = "";
            std::vector<int> followers;
            std::vector<int> following;
            std::vector<Post> posts;
            
            // Process user's children to extract data
            for (NodeClass* child : currentNode->getChildren()) {
                std::string tag = child->getTag();
                
                if (tag == "id") {
                    userId = std::stoi(child->getText());
                } 
                else if (tag == "name") {
                    userName = child->getText();
                }
                else if (tag == "followers") {
                    followers = splitToInt(child->getText());
                }
                else if (tag == "following") {
                    following = splitToInt(child->getText());
                }
                else if (tag == "posts") {
                    // Process posts
                    for (NodeClass* postNode : child->getChildren()) {
                        if (postNode->getTag() == "post") {
                            Post post;
                            
                            for (NodeClass* postField : postNode->getChildren()) {
                                std::string postTag = postField->getTag();
                                
                                if (postTag == "id") {
                                    post.id = std::stoi(postField->getText());
                                }
                                else if (postTag == "topic") {
                                    post.topic = postField->getText();
                                }
                                else if (postTag == "body") {
                                    post.body = postField->getText();
                                }
                            }
                            
                            posts.push_back(post);
                        }
                    }
                }
                
                // Add children to stack for further traversal (if needed)
                for (NodeClass* grandChild : child->getChildren()) {
                    nodeStack.push(grandChild);
                }
            }
            
            // Create the UserNode with extracted data
            user = new UserNode(userId, userName, followers, following, posts);
            users.push_back(user);
        }
        
        // Continue DFS traversal
        for (NodeClass* child : currentNode->getChildren()) {
            nodeStack.push(child);
        }
    }
    
    return users;
}

// Alternative recursive DFS implementation
void extractUsersDFS(NodeClass* node, std::vector<UserNode*>& users) {
    if (!node) {
        return;
    }
    
    // Process current node
    if (node->getTag() == "user") {
        // Extract user data (similar to above)
        int userId = 0;
        std::string userName = "";
        std::vector<int> followers;
        std::vector<int> following;
        std::vector<Post> posts;
        
        for (NodeClass* child : node->getChildren()) {
            std::string tag = child->getTag();
            
            if (tag == "id") {
                userId = std::stoi(child->getText());
            } 
            else if (tag == "name") {
                userName = child->getText();
            }
            else if (tag == "followers") {
                followers = splitToInt(child->getText());
            }
            else if (tag == "following") {
                following = splitToInt(child->getText());
            }
            else if (tag == "posts") {
                // Process posts recursively
                for (NodeClass* postNode : child->getChildren()) {
                    if (postNode->getTag() == "post") {
                        Post post;
                        
                        for (NodeClass* postField : postNode->getChildren()) {
                            std::string postTag = postField->getTag();
                            
                            if (postTag == "id") {
                                post.id = std::stoi(postField->getText());
                            }
                            else if (postTag == "topic") {
                                post.topic = postField->getText();
                            }
                            else if (postTag == "body") {
                                post.body = postField->getText();
                            }
                        }
                        
                        posts.push_back(post);
                    }
                }
            }
        }
        
        UserNode* user = new UserNode(userId, userName, followers, following, posts);
        users.push_back(user);
    }
    
    // Recursively process children
    for (NodeClass* child : node->getChildren()) {
        extractUsersDFS(child, users);
    }
}

// Main function to call (wrapper)
std::vector<UserNode*> getUsersFromXML(NodeClass* root) {
    std::vector<UserNode*> users;
    extractUsersDFS(root, users);
    return users;
}

// Clean up allocated UserNode memory
void cleanupUsers(vector<UserNode*>& users) {
    for (UserNode* user : users) {
        delete user;
    }
    users.clear();
}

// Usage example:
// Parser parser(tokens);
// NodeClass* root = parser.parse();
// std::vector<UserNode*> users = getUsersFromXML(root);
// Graph graph(users); // Create graph from users