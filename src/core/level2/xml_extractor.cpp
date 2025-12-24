#include "../parser.h"
#include "UserNode.hpp"
#include "xml_extractor.hpp"
#include <vector>
#include <sstream>
#include <algorithm>

// Helper function to split comma-separated string into vector of integers
std::vector<int> splitToInt(const std::string &str)
{
    std::vector<int> result;
    std::stringstream ss(str);
    std::string item;

    while (std::getline(ss, item, ','))
    {
        // Remove whitespace
        item.erase(std::remove_if(item.begin(), item.end(), ::isspace), item.end());
        if (!item.empty())
        {
            result.push_back(std::stoi(item));
        }
    }

    return result;
}

// Extract users from XML tree - FIXED VERSION
std::vector<UserNode *> extractUsersFromTree(NodeClass *root)
{
    std::vector<UserNode *> users;

    if (!root)
    {
        return users;
    }

    // DFS traversal stack
    std::stack<NodeClass *> nodeStack;
    nodeStack.push(root);

    while (!nodeStack.empty())
    {
        NodeClass *currentNode = nodeStack.top();
        nodeStack.pop();

        // Check if this node represents a user
        if (currentNode->getTag() == "user")
        {
            // Create a new UserNode
            UserNode *user = nullptr;
            int userId = 0;
            std::string userName = "";
            std::vector<int> followers;
            std::vector<int> following; // Will be empty since XML doesn't have following
            std::vector<Post> posts;

            // Process user's children to extract data
            for (NodeClass *child : currentNode->getChildren())
            {
                std::string tag = child->getTag();

                if (tag == "id")
                {
                    userId = std::stoi(child->getText());
                }
                else if (tag == "name")
                {
                    userName = child->getText();
                }
                else if (tag == "followers")
                {
                    // New structure: <follower><id>X</id></follower>
                    for (NodeClass *followerNode : child->getChildren())
                    {
                        if (followerNode->getTag() == "follower")
                        {
                            for (NodeClass *idNode : followerNode->getChildren())
                            {
                                if (idNode->getTag() == "id")
                                {
                                    followers.push_back(std::stoi(idNode->getText()));
                                }
                            }
                        }
                    }
                }
                else if (tag == "following")
                {
                    // Handle following if it exists in XML
                    following = splitToInt(child->getText());
                }
                else if (tag == "posts")
                {
                    // Process posts
                    for (NodeClass *postNode : child->getChildren())
                    {
                        if (postNode->getTag() == "post")
                        {
                            Post post;
                            post.id = posts.size() + 1; // Generate ID if not in XML

                            for (NodeClass *postField : postNode->getChildren())
                            {
                                std::string postTag = postField->getTag();

                                if (postTag == "body")
                                {
                                    post.body = postField->getText();
                                }
                                else if (postTag == "topics")
                                {
                                    // Extract topics into vector
                                    for (NodeClass *topicNode : postField->getChildren())
                                    {
                                        if (topicNode->getTag() == "topic")
                                        {
                                            post.topics.push_back(topicNode->getText());
                                        }
                                    }
                                }
                                else if (postTag == "id")
                                {
                                    post.id = std::stoi(postField->getText());
                                }
                                else if (postTag == "topic")
                                {
                                    post.topics.push_back(postField->getText());
                                }
                            }

                            posts.push_back(post);
                        }
                    }
                }

                // Add children to stack for further traversal
                for (NodeClass *grandChild : child->getChildren())
                {
                    nodeStack.push(grandChild);
                }
            }

            // Create the UserNode with extracted data
            user = new UserNode(userId, userName, followers, following, posts);
            users.push_back(user);
        }

        // Continue DFS traversal
        for (NodeClass *child : currentNode->getChildren())
        {
            nodeStack.push(child);
        }
    }

    return users;
}

// Alternative recursive DFS implementation - FIXED VERSION
void extractUsersDFS(NodeClass *node, std::vector<UserNode *> &users)
{
    if (!node)
    {
        return;
    }

    // Process current node
    if (node->getTag() == "user")
    {
        // Extract user data
        int userId = 0;
        std::string userName = "";
        std::vector<int> followers;
        std::vector<int> following;
        std::vector<Post> posts;

        for (NodeClass *child : node->getChildren())
        {
            std::string tag = child->getTag();

            if (tag == "id")
            {
                userId = std::stoi(child->getText());
            }
            else if (tag == "name")
            {
                userName = child->getText();
            }
            else if (tag == "followers")
            {
                // Extract follower IDs from nested structure
                for (NodeClass *followerNode : child->getChildren())
                {
                    if (followerNode->getTag() == "follower")
                    {
                        for (NodeClass *idNode : followerNode->getChildren())
                        {
                            if (idNode->getTag() == "id")
                            {
                                followers.push_back(std::stoi(idNode->getText()));
                            }
                        }
                    }
                }
            }
            else if (tag == "following")
            {
                // Handle following if it exists
                following = splitToInt(child->getText());
            }
            else if (tag == "posts")
            {
                // Process posts
                for (NodeClass *postNode : child->getChildren())
                {
                    if (postNode->getTag() == "post")
                    {
                        Post post;
                        post.id = posts.size() + 1;

                        for (NodeClass *postField : postNode->getChildren())
                        {
                            std::string postTag = postField->getTag();

                            if (postTag == "body")
                            {
                                post.body = postField->getText();
                            }
                            else if (postTag == "topics")
                            {
                                // Handle topics structure
                                for (NodeClass *topicNode : postField->getChildren())
                                {
                                    if (topicNode->getTag() == "topic")
                                    {
                                        post.topics.push_back(topicNode->getText());
                                    }
                                }
                            }
                        }

                        posts.push_back(post);
                    }
                }
            }
        }

        UserNode *user = new UserNode(userId, userName, followers, following, posts);
        users.push_back(user);
    }

    // Recursively process children
    for (NodeClass *child : node->getChildren())
    {
        extractUsersDFS(child, users);
    }
}

// Main function to call (wrapper)
std::vector<UserNode *> getUsersFromXML(NodeClass *root)
{
    std::vector<UserNode *> users;
    extractUsersDFS(root, users);
    return users;
}

// Clean up allocated UserNode memory
void cleanupUsers(std::vector<UserNode *> &users)
{
    if (users.empty())
        return;
    for (UserNode *user : users)
    {
        delete user;
    }
    users.clear();
}