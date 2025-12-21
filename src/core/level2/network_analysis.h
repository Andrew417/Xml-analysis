#ifndef NETWORK_ANALYSIS_H
#define NETWORK_ANALYSIS_H

#include "graph.h"
#include "UserNode.hpp"
#include <vector>
#include <unordered_set>
#include <queue>
#include <iostream>

class NetworkAnalysis {
private:
    Graph* graph;
    
    // Private helper functions
    std::vector<UserNode*> getFollowing(UserNode* user) const;
    std::vector<UserNode*> getFollowers(UserNode* user) const;

public:
    // Constructor
    NetworkAnalysis(Graph* graph) : graph(graph) {}
    
    // === Core Network Analysis Functions ===
    
    // 1. Find most influential user (has the most followers)
    UserNode* findMostInfluentialUser() const;
    
    // 2. Find most active user (most connected - follows + followed by many users)
    UserNode* findMostActiveUser() const;
    
    // 3. Find mutual followers between n users
    std::vector<UserNode*> findMutualFollowersForNUsers(const std::vector<UserNode*>& users) const;
    std::vector<UserNode*> findMutualFollowersForNUserIds(const std::vector<int>& userIds) const;
    
    // 4. Suggest users to follow (followers of followers)
    std::vector<UserNode*> suggestUsersToFollow(UserNode* user) const;
    std::vector<UserNode*> suggestUsersToFollowById(int userId) const;
    
    // === Helper/Utility Functions ===
    
    // Degree analysis
    int getInDegree(UserNode* user) const;      // Number of followers
    int getOutDegree(UserNode* user) const;     // Number of people user follows
    int getTotalDegree(UserNode* user) const;   // Total connections
    
    // Friend suggestions (BFS-based)
    std::vector<UserNode*> suggestFriends(UserNode* user, int depth = 2) const;
    
    // Mutual followers between two users
    std::vector<UserNode*> getMutualFollowers(UserNode* user1, UserNode* user2) const;
    
    // Analysis reports
    void printNetworkAnalysisReport() const;
    void printUserAnalysis(UserNode* user) const;
    
    // Top lists
    std::vector<UserNode*> getTopInfluentialUsers(int n) const;
    std::vector<UserNode*> getTopActiveUsers(int n) const;
    
    // Statistics
    void printGraphStatistics() const;
    
    // Debug function
    void debugGraphStructure() const;
    
    // === Setter ===
    void setGraph(Graph* newGraph) { graph = newGraph; }
};

#endif