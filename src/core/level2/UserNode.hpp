#ifndef USERNODE_HPP
#define USERNODE_HPP

#include <iostream>
#include <vector>
#include <string>

// All the details of any post
// Is temporary here until Mark finishes the post search
struct Post
{
    int id;                          // unique post id
    std::vector<std::string> topics; // multiple topics for a post
    std::string body;                // the post text
};

// A class for each user in the network
// Is used as vertices in the graph
class UserNode
{
private:
    int id;                     // id of current user
    std::string name;           // name of current user
    std::vector<int> followers; // List of user IDs that follow this user (incoming edges)
    std::vector<int> following; // List of user IDs that this user follows (outgoing edges)
    std::vector<Post> posts;    // Posts by this user

public:
    // Constructors
    UserNode();
    UserNode(int id, const std::string &name);
    UserNode(int id, const std::string &name, const std::vector<int> &followers,
             const std::vector<int> &following, const std::vector<Post> &posts);

    // Getters
    int getId() const;
    std::string getName() const;
    std::vector<int> getFollowers() const; // Who follows this user
    std::vector<int> getFollowing() const; // Who this user follows
    std::vector<Post> getPosts() const;

    // Setters
    void setId(int id);
    void setName(const std::string &name);
    void setFollowers(const std::vector<int> &followers);
    void setFollowing(const std::vector<int> &following);
    void setPosts(const std::vector<Post> &posts);

    // Add methods
    void addFollower(int followerId);
    void addFollowing(int followingId);
    void addPost(const Post &post);

    // Search methods
    std::vector<Post> searchPostsByTopic(const std::string &topic) const;
    std::vector<Post> searchPostsByKeyword(const std::string &keyword) const;

    // Returns true if the current user equals the other User
    bool operator==(const UserNode &other) const;

    // Utility methods
    void printUserInfo() const;
};

#endif