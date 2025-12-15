#include "UserNode.hpp"

UserNode::UserNode(int id, int name, std::vector<int> followers, std::vector<Post> posts){
    this-> id = id;
    this->name = name;

    // Find a way to initialize the two vectors
    // This depends on your implementation of the extraction function
}

bool UserNode::operator==(const UserNode& other) const {
    return (id == other.id);
}

std::vector<int> UserNode::getFollowers(){
    return followers;
}
