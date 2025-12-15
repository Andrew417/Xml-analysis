#include <bits/stdc++.h>

// A <follower> means that this user follows the follower

struct Post
{
    int id;             // unique post id
    std::string topic;
    std::string body;   // the post text
};

class UserNode
{
private:
    int id;                         // id of current user
    std::string name;               // name of current user
    std::vector<int> followers;     // List of this users followings
    std::vector<Post> posts;        // Posts by this user

public:
    UserNode(int id, int name, std::vector<int> followers, std::vector<Post> posts);

    bool operator==(const UserNode& other) const;

    std::vector<int> getFollowers();
};

//=== Unweighted Directed Graph Implementation (Adjacency Matrix) ===
// To Do: Check if each user knows his own followers
class Graph
{
private:
    const int NULL_EDGE = 0;
    int currentVertices;                
    int maxVertices;                    // Max number of vertices
    int **followerMatrix;               // Adjacency Matrix
    bool *marks;                        // Bool to check whether this node was visited
    std::vector<UserNode> vertices;     // Vector with vertex names

    // Extract vertices from the vertices vector
    void extractVertices();
    // Extract connections from the vertices vector 
    void extractfollowerMatrix();

public:
    //=== Constructors ===
    Graph(int maxVertices);
    Graph(std::vector<UserNode> &myVector);
    //~Graph(); // Deconstructor

    // === Methods ===

    // Empty the graph
    void makeEmpty();
    // Checks if the graph is empty
    bool isEmpty() const;
    // Checks if the graph is empty
    bool isFull() const;

    // === Expansion ===

    // Add a vertex to the graph
    void addVertex(UserNode v);

    // Add a connection between two vertices
    void addEdge(UserNode startVertex, UserNode endVertex);

    // Simple array searching, O(n)
    int findIndex(UserNode &v) const;

    // === For Traversal ===

    // This method explores the node to find its neighbours
    void getToVertices(UserNode v, std::queue<UserNode> &q);

    // === Marking ===

    // Reset all the markings
    void clearMarks();

    // Mark a vertex as visited
    void markVertex(UserNode v);

    // Checks if a vertex is marked
    bool isMarked(UserNode v) const;

    // === Project Specific ===

    // Return a list of posts by searching for a word or a topic
    std::vector<Post> postSearch(std::string word);

};

// === Code for creating a graph from the tree ===