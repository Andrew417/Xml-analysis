#include "network_analysis.h"
#include <algorithm>
#include <queue>
#include <unordered_map>

// === Private Helper Functions ===

std::vector<UserNode *> NetworkAnalysis::getFollowing(UserNode *user) const
{
    if (!graph || !user)
        return {};
    return graph->getFollowing(user);
}

std::vector<UserNode *> NetworkAnalysis::getFollowers(UserNode *user) const
{
    if (!graph || !user)
        return {};
    return graph->getFollowers(user);
}

// === Helper Functions for Degree Calculation ===

int NetworkAnalysis::getInDegree(UserNode *user) const
{
    if (!graph || !user)
        return 0;
    return getFollowers(user).size();
}

int NetworkAnalysis::getOutDegree(UserNode *user) const
{
    if (!graph || !user)
        return 0;
    return getFollowing(user).size();
}

int NetworkAnalysis::getTotalDegree(UserNode *user) const
{
    return getInDegree(user) + getOutDegree(user);
}

// === Debug function ===
void NetworkAnalysis::debugGraphStructure() const
{
    if (!graph)
    {
        std::cout << "Graph is null!" << std::endl;
        return;
    }

    std::vector<UserNode *> allUsers = graph->getAllUsers();
    std::cout << "\n=== DEBUG: NetworkAnalysis View ===" << std::endl;
    std::cout << "Total users: " << allUsers.size() << std::endl;

    for (UserNode *user : allUsers)
    {
        std::cout << "\nUser: " << user->getName() << " (ID: " << user->getId() << ")" << std::endl;

        std::vector<UserNode *> followers = getFollowers(user);
        std::vector<UserNode *> following = getFollowing(user);

        std::cout << "  NetworkAnalysis.getFollowers(): ";
        for (UserNode *u : followers)
            std::cout << u->getId() << " ";
        std::cout << "[" << followers.size() << "]" << std::endl;

        std::cout << "  NetworkAnalysis.getFollowing(): ";
        for (UserNode *u : following)
            std::cout << u->getId() << " ";
        std::cout << "[" << following.size() << "]" << std::endl;

        std::cout << "  Degrees - In: " << getInDegree(user)
                  << ", Out: " << getOutDegree(user)
                  << ", Total: " << getTotalDegree(user) << std::endl;
    }
    std::cout << "===================================" << std::endl;
}

// === Core Network Analysis Functions ===

UserNode *NetworkAnalysis::findMostInfluentialUser() const
{
    if (!graph || graph->isEmpty())
    {
        return nullptr;
    }

    UserNode *mostInfluential = nullptr;
    int maxFollowers = -1;
    std::vector<UserNode *> allUsers = graph->getAllUsers();

    for (UserNode *user : allUsers)
    {
        int followersCount = getInDegree(user);

        if (followersCount > maxFollowers)
        {
            maxFollowers = followersCount;
            mostInfluential = user;
        }
    }

    return mostInfluential;
}

UserNode *NetworkAnalysis::findMostActiveUser() const
{
    if (!graph || graph->isEmpty())
    {
        return nullptr;
    }

    UserNode *mostActive = nullptr;
    int maxConnections = -1;
    std::vector<UserNode *> allUsers = graph->getAllUsers();

    for (UserNode *user : allUsers)
    {
        int totalConnections = getTotalDegree(user);

        if (totalConnections > maxConnections)
        {
            maxConnections = totalConnections;
            mostActive = user;
        }
    }

    return mostActive;
}

// 3. Find mutual followers between n users
std::vector<UserNode *> NetworkAnalysis::findMutualFollowersForNUsers(const std::vector<UserNode *> &users) const
{
    std::vector<UserNode *> mutualFollowers;

    if (!graph || users.empty())
    {
        return mutualFollowers;
    }

    // Start with followers of first user
    std::vector<UserNode *> firstUserFollowers = getFollowers(users[0]);

    // If only one user, return all their followers
    if (users.size() == 1)
    {
        return firstUserFollowers;
    }

    // Create a set of user IDs from first user's followers for efficient lookup
    std::unordered_set<int> mutualFollowerIds;
    for (UserNode *follower : firstUserFollowers)
    {
        mutualFollowerIds.insert(follower->getId());
    }

    // Intersect with followers of each other user
    for (size_t i = 1; i < users.size(); i++)
    {
        std::vector<UserNode *> currentFollowers = getFollowers(users[i]);
        std::unordered_set<int> currentFollowerIds;

        // Create set of current user's follower IDs
        for (UserNode *follower : currentFollowers)
        {
            currentFollowerIds.insert(follower->getId());
        }

        // Remove IDs that aren't in current user's followers
        auto it = mutualFollowerIds.begin();
        while (it != mutualFollowerIds.end())
        {
            if (currentFollowerIds.find(*it) == currentFollowerIds.end())
            {
                it = mutualFollowerIds.erase(it);
            }
            else
            {
                ++it;
            }
        }

        // If no mutual followers left, break early
        if (mutualFollowerIds.empty())
        {
            break;
        }
    }

    // Convert IDs back to UserNode pointers
    for (int id : mutualFollowerIds)
    {
        UserNode *user = graph->getVertexById(id);
        if (user)
        {
            mutualFollowers.push_back(user);
        }
    }

    return mutualFollowers;
}

std::vector<UserNode *> NetworkAnalysis::findMutualFollowersForNUserIds(const std::vector<int> &userIds) const
{
    std::vector<UserNode *> userNodes;

    if (!graph)
        return userNodes;

    // Convert IDs to UserNode pointers
    for (int id : userIds)
    {
        UserNode *user = graph->getVertexById(id);
        if (user)
        {
            userNodes.push_back(user);
        }
    }

    // Call the other version
    return findMutualFollowersForNUsers(userNodes);
}

// 4. Suggest users to follow (followers of followers)
std::vector<UserNode *> NetworkAnalysis::suggestUsersToFollow(UserNode *user) const
{
    std::vector<UserNode *> suggestions;

    if (!graph || !user)
    {
        return suggestions;
    }

    // Correct approach: suggestions = followers-of-my-following
    // i.e., for each user I follow, take their followers, then
    // exclude myself and anyone I already follow.

    // Get users this user follows (outgoing edges)
    std::vector<UserNode *> following = getFollowing(user);

    // Build exclusion set: exclude self and already-followed users
    std::unordered_set<int> excludeIds;
    excludeIds.insert(user->getId());
    for (UserNode *f : following)
        excludeIds.insert(f->getId());

    // Collect suggested IDs (ensure uniqueness)
    std::unordered_set<int> suggestedIds;
    for (UserNode *followedUser : following)
    {
        std::vector<UserNode *> followersOfFollowed = getFollowers(followedUser);
        for (UserNode *candidate : followersOfFollowed)
        {
            int cid = candidate->getId();
            if (excludeIds.find(cid) == excludeIds.end())
            {
                suggestedIds.insert(cid);
            }
        }
    }

    // Convert IDs back to UserNode pointers
    for (int id : suggestedIds)
    {
        UserNode *suggestedUser = graph->getVertexById(id);
        if (suggestedUser)
            suggestions.push_back(suggestedUser);
    }

    return suggestions;
}

std::vector<UserNode *> NetworkAnalysis::suggestUsersToFollowById(int userId) const
{
    if (!graph)
        return {};

    UserNode *user = graph->getVertexById(userId);
    return suggestUsersToFollow(user);
}

// === Friend Suggestions (BFS-based) ===
std::vector<UserNode *> NetworkAnalysis::suggestFriends(UserNode *user, int depth) const
{
    std::vector<UserNode *> suggestions;
    if (!graph || !user)
        return suggestions;

    // BFS implementation for friend suggestions
    std::unordered_set<int> visited;
    std::queue<std::pair<UserNode *, int>> q; // pair<node, distance>

    q.push({user, 0});
    visited.insert(user->getId());

    while (!q.empty())
    {
        auto [current, dist] = q.front();
        q.pop();

        // Add to suggestions if within depth and not direct friend (distance > 1)
        if (dist > 1 && dist <= depth)
        {
            suggestions.push_back(current);
        }

        // Continue BFS if not reached max depth
        if (dist < depth)
        {
            std::vector<UserNode *> neighbors = getFollowing(current);

            for (UserNode *neighbor : neighbors)
            {
                if (visited.find(neighbor->getId()) == visited.end())
                {
                    visited.insert(neighbor->getId());
                    q.push({neighbor, dist + 1});
                }
            }
        }
    }

    return suggestions;
}

// === Mutual Followers between Two Users ===
std::vector<UserNode *> NetworkAnalysis::getMutualFollowers(UserNode *user1, UserNode *user2) const
{
    std::vector<UserNode *> mutual;
    if (!graph || !user1 || !user2)
        return mutual;

    std::vector<int> userIds = {user1->getId(), user2->getId()};
    return findMutualFollowersForNUserIds(userIds);
}

// === Analysis Reports ===
void NetworkAnalysis::printNetworkAnalysisReport() const
{
    if (!graph)
    {
        std::cout << "No graph available for analysis.\n";
        return;
    }

    // Debug first
    debugGraphStructure();

    std::cout << "\n=== NETWORK ANALYSIS REPORT ===\n\n";

    // Most influential user
    UserNode *influential = findMostInfluentialUser();
    if (influential)
    {
        std::cout << "1. MOST INFLUENTIAL USER:\n";
        std::cout << "   Name: " << influential->getName() << "\n";
        std::cout << "   ID: " << influential->getId() << "\n";
        std::cout << "   Followers: " << getInDegree(influential) << "\n";
        std::cout << "   Following: " << getOutDegree(influential) << "\n";
        std::cout << "   Total connections: " << getTotalDegree(influential) << "\n\n";
    }
    else
    {
        std::cout << "1. MOST INFLUENTIAL USER: None found\n\n";
    }

    // Most active user
    UserNode *active = findMostActiveUser();
    if (active && active != influential)
    {
        std::cout << "2. MOST ACTIVE USER:\n";
        std::cout << "   Name: " << active->getName() << "\n";
        std::cout << "   ID: " << active->getId() << "\n";
        std::cout << "   Followers: " << getInDegree(active) << "\n";
        std::cout << "   Following: " << getOutDegree(active) << "\n";
        std::cout << "   Total connections: " << getTotalDegree(active) << "\n\n";
    }

    // Top influential users
    std::vector<UserNode *> topInfluential = getTopInfluentialUsers(5);
    if (!topInfluential.empty())
    {
        std::cout << "3. TOP 5 INFLUENTIAL USERS:\n";
        for (size_t i = 0; i < topInfluential.size(); i++)
        {
            std::cout << "   " << (i + 1) << ". " << topInfluential[i]->getName()
                      << " (ID: " << topInfluential[i]->getId()
                      << ") - " << getInDegree(topInfluential[i]) << " followers\n";
        }
        std::cout << "\n";
    }

    printGraphStatistics();
    std::cout << "===============================\n";
}

void NetworkAnalysis::printUserAnalysis(UserNode *user) const
{
    if (!graph || !user)
    {
        std::cout << "Invalid user for analysis.\n";
        return;
    }

    std::cout << "\n=== USER ANALYSIS: " << user->getName() << " ===\n";
    std::cout << "User ID: " << user->getId() << "\n";
    std::cout << "Followers: " << getInDegree(user) << "\n";
    std::cout << "Following: " << getOutDegree(user) << "\n";
    std::cout << "Total connections: " << getTotalDegree(user) << "\n";

    // Get suggestions
    std::vector<UserNode *> suggestions = suggestUsersToFollow(user);
    std::cout << "Suggested users to follow: " << suggestions.size() << "\n";

    if (!suggestions.empty())
    {
        std::cout << "Top suggestions:\n";
        int displayCount = std::min(5, (int)suggestions.size());
        for (int i = 0; i < displayCount; i++)
        {
            std::cout << "  " << (i + 1) << ". " << suggestions[i]->getName()
                      << " (ID: " << suggestions[i]->getId() << ")\n";
        }
    }
    std::cout << "=============================\n";
}

// === Top Lists ===
std::vector<UserNode *> NetworkAnalysis::getTopInfluentialUsers(int n) const
{
    if (!graph)
        return {};

    std::vector<std::pair<int, UserNode *>> usersWithFollowers;
    std::vector<UserNode *> allUsers = graph->getAllUsers();

    // Create pairs of (followerCount, user)
    for (UserNode *user : allUsers)
    {
        usersWithFollowers.push_back({getInDegree(user), user});
    }

    // Sort in descending order by follower count
    std::sort(usersWithFollowers.begin(), usersWithFollowers.end(),
              [](const std::pair<int, UserNode *> &a, const std::pair<int, UserNode *> &b)
              {
                  return a.first > b.first;
              });

    // Get top N users
    std::vector<UserNode *> topUsers;
    int count = std::min(n, (int)usersWithFollowers.size());
    for (int i = 0; i < count; i++)
    {
        topUsers.push_back(usersWithFollowers[i].second);
    }

    return topUsers;
}

std::vector<UserNode *> NetworkAnalysis::getTopActiveUsers(int n) const
{
    if (!graph)
        return {};

    std::vector<std::pair<int, UserNode *>> usersWithConnections;
    std::vector<UserNode *> allUsers = graph->getAllUsers();

    // Create pairs of (totalConnections, user)
    for (UserNode *user : allUsers)
    {
        usersWithConnections.push_back({getTotalDegree(user), user});
    }

    // Sort in descending order by total connections
    std::sort(usersWithConnections.begin(), usersWithConnections.end(),
              [](const std::pair<int, UserNode *> &a, const std::pair<int, UserNode *> &b)
              {
                  return a.first > b.first;
              });

    // Get top N users
    std::vector<UserNode *> topUsers;
    int count = std::min(n, (int)usersWithConnections.size());
    for (int i = 0; i < count; i++)
    {
        topUsers.push_back(usersWithConnections[i].second);
    }

    return topUsers;
}

// === Statistics ===
void NetworkAnalysis::printGraphStatistics() const
{
    if (!graph)
    {
        std::cout << "No graph available for statistics.\n";
        return;
    }

    std::vector<UserNode *> allUsers = graph->getAllUsers();
    int totalUsers = allUsers.size();

    if (totalUsers == 0)
    {
        std::cout << "Graph is empty.\n";
        return;
    }

    int totalFollowers = 0;
    int totalFollowing = 0;
    int maxFollowers = 0;
    int maxFollowing = 0;

    for (UserNode *user : allUsers)
    {
        int followers = getInDegree(user);
        int following = getOutDegree(user);

        totalFollowers += followers;
        totalFollowing += following;

        if (followers > maxFollowers)
            maxFollowers = followers;
        if (following > maxFollowing)
            maxFollowing = following;
    }

    std::cout << "\nGRAPH STATISTICS:\n";
    std::cout << "Total users: " << totalUsers << "\n";
    std::cout << "Total follower relationships: " << totalFollowers << "\n";
    std::cout << "Total following relationships: " << totalFollowing << "\n";
    std::cout << "Average followers per user: "
              << (float)totalFollowers / totalUsers << "\n";
    std::cout << "Average following per user: "
              << (float)totalFollowing / totalUsers << "\n";
    std::cout << "Maximum followers: " << maxFollowers << "\n";
    std::cout << "Maximum following: " << maxFollowing << "\n";
}