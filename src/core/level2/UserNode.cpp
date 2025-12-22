#include "UserNode.hpp"
#include <algorithm>

// Default constructor
UserNode::UserNode()
{
    id = 0;
    name = "";
}

// Constructor with id and name
UserNode::UserNode(int id, const std::string &name)
{
    this->id = id;
    this->name = name;
}

// Full constructor
UserNode::UserNode(int id, const std::string &name,
                   const std::vector<int> &followers,
                   const std::vector<int> &following,
                   const std::vector<Post> &posts)
{
    this->id = id;
    this->name = name;
    this->followers = followers;
    this->following = following;
    this->posts = posts;

    // Find a way to initialize the two vectors
    // This depends on your implementation of the extraction function
}

// Getters
int UserNode::getId() const
{
    return id;
}

std::string UserNode::getName() const
{
    return name;
}

std::vector<int> UserNode::getFollowers() const
{
    return followers;
}

std::vector<int> UserNode::getFollowing() const
{
    return following;
}

std::vector<Post> UserNode::getPosts() const
{
    return posts;
}

// Setters
void UserNode::setId(int id)
{
    this->id = id;
}

void UserNode::setName(const std::string &name)
{
    this->name = name;
}

void UserNode::setFollowers(const std::vector<int> &followers)
{
    this->followers = followers;
}

void UserNode::setFollowing(const std::vector<int> &following)
{
    this->following = following;
}

void UserNode::setPosts(const std::vector<Post> &posts)
{
    this->posts = posts;
}

// Add methods
void UserNode::addFollower(int followerId)
{
    // Check if not already in followers
    if (std::find(followers.begin(), followers.end(), followerId) == followers.end())
    {
        followers.push_back(followerId);
    }
}

void UserNode::addFollowing(int followingId)
{
    // Check if not already in following
    if (std::find(following.begin(), following.end(), followingId) == following.end())
    {
        following.push_back(followingId);
    }
}

void UserNode::addPost(const Post &post)
{
    posts.push_back(post);
}

// Search methods
std::vector<Post> UserNode::searchPostsByTopic(const std::string &topic) const
{
    std::vector<Post> result;
    for (const auto &post : posts)
    {
        // Check if the post contains the searched topic
        for (const auto &postTopic : post.topics)
        {
            if (postTopic == topic)
            {
                result.push_back(post);
                break; // Only add post once
            }
        }
    }
    return result;
}

std::vector<Post> UserNode::searchPostsByKeyword(const std::string &keyword) const
{
    std::vector<Post> result;
    for (const auto &post : posts)
    {
        // Search in topic(s) and body
        bool found = post.body.find(keyword) != std::string::npos;
        if (!found)
        {
            for (const auto &postTopic : post.topics)
            {
                if (postTopic.find(keyword) != std::string::npos)
                {
                    found = true;
                    break;
                }
            }
        }
        if (found)
        {
            result.push_back(post);
        }
    }
    return result;
}

// Equality operator
bool UserNode::operator==(const UserNode &other) const
{
    return (id == other.id);
}

// Utility method
void UserNode::printUserInfo() const
{
    std::cout << "User ID: " << id << std::endl;
    std::cout << "Name: " << name << std::endl;
    std::cout << "Followers (" << followers.size() << "): ";
    for (int followerId : followers)
    {
        std::cout << followerId << " ";
    }
    std::cout << std::endl;
    std::cout << "Following (" << following.size() << "): ";
    for (int followingId : following)
    {
        std::cout << followingId << " ";
    }
    std::cout << std::endl;
    /*
    std::cout << "Posts (" << posts.size() << "):" << std::endl;
    for (const auto& post : posts) {
        std::cout << "  Post ID: " << post.id
                  << ", Topic: " << post.topic
                  << ", Body: " << post.body.substr(0, 50)
                  << (post.body.length() > 50 ? "..." : "")
                  << std::endl;
    }
    std::cout << std::endl;*/
}
