#ifndef XML_EXTRACTOR_HPP
#define XML_EXTRACTOR_HPP

#include "UserNode.hpp"
#include <vector>

// Helper function to split comma-separated string into vector of integers
std::vector<int> splitToInt(const std::string& str);

// Extract users from XML tree
std::vector<UserNode*> extractUsersFromTree(NodeClass* root);

// Main function to call (wrapper)
std::vector<UserNode*> getUsersFromXML(NodeClass* root);

// Clean up allocated UserNode memory
void cleanupUsers(std::vector<UserNode*>& users);

#endif