#include <iostream>
#include <vector>
#include "post_search.h"

// All the details of any post
// Is temporary here until Mark finishes the post search
struct Post
{
    int id;             // unique post id
    std::string topic;
    std::string body;   // the post text
};

// A class for each user in the network
// Is used as vertices in the graph
class UserNode
{
private:
    // A <follower> means that this user follows the follower
    int id;                         // id of current user
    std::string name;               // name of current user
    std::vector<int> followers;     // List of this users followings
    std::vector<Post> posts;        // Posts by this user

public:
    UserNode(int id, int name, std::vector<int> followers, std::vector<Post> posts);

    // Returns true if the current user equals the other User 
    bool operator==(const UserNode& other) const;

    // Returns a vector of followers (followings)
    std::vector<int> getFollowers();
};
