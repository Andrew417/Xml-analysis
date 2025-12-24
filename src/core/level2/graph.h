#ifndef GRAPH_H
#define GRAPH_H

#include <bits/stdc++.h>
#include "UserNode.hpp"

// === Unweighted Directed Graph Implementation (Adjacency Matrix) ===
class Graph
{
private:
    const int NULL_EDGE = 0;
    int currentVertices;              // Current number of users
    int maxVertices;                  // Max number of users(vertices)
    int **adjacencyMatrix;            // Adjacency Matrix
    bool *marks;                      // Bool to check whether this node was visited
    std::vector<UserNode *> vertices; // Vector with vertex names

public:
    //=== Constructors ===
    Graph(int maxVertices);                   // Constructor which takes maxVertices
    Graph(std::vector<UserNode *> &myVector); // Constructs a graph from a tree
    //~Graph(); // Deconstructor

    // === Methods ===
    void makeEmpty();     // Empty the graph
    bool isEmpty() const; // Checks if the graph is empty
    bool isFull() const;  // Checks if the graph is empty

    // === Vertex Operations ===
    void addVertex(UserNode *v);           // Add a vertex to the graph
    int findIndex(UserNode *v) const;      // Find index of vertex (Simple array searching), O(n)
    UserNode *getVertexById(int id) const; // Get vertex by user ID

    // === Edge Operations ===
    void addEdge(UserNode *startVertex, UserNode *endVertex); // Add directed edge
    void buildFromUserFollowing();                            // Build graph from user following lists
    bool hasEdge(UserNode *from, UserNode *to) const;         // Check if edge exists

    // === Graph Analysis ===
    std::vector<UserNode *> getFollowers(UserNode *user) const;                   // Who follows this user
    std::vector<UserNode *> getFollowing(UserNode *user) const;                   // Who this user follows
    std::vector<UserNode *> suggestFriends(UserNode *user, int depth = 2);        // Friend suggestions
    std::vector<UserNode *> getMutualFollowers(UserNode *user1, UserNode *user2); // Mutual followers
    int getInDegree(UserNode *user) const;                                        // Number of followers
    int getOutDegree(UserNode *user) const;                                       // Number of people user follows

    // === For Traversal ===
    void getAdjacentVertices(UserNode *v, std::queue<UserNode *> &q); // Get neighbors
    std::vector<UserNode *> BFS(UserNode *start);                     // Breadth First Search

    // === Marking ===
    void clearMarks();                // Reset all markings
    void markVertex(UserNode *v);     // Mark a vertex as visited
    bool isMarked(UserNode *v) const; // Check if a vertex is marked

    // === Post Search ===
    std::vector<Post> searchPostsByKeyword(const std::string &keyword); // Search all posts
    std::vector<Post> searchPostsByTopic(const std::string &topic);     // Search by topic
    void printGraph() const;                                            // Print graph structure

    // === Utility ===
    int getNumVertices() const { return currentVertices; }
    std::vector<UserNode *> getAllUsers() const { return vertices; }

    // === Dot Format ===
    std::string toDOTFormat() const;                                                  // Convert graph to DOT format
    bool saveDOT(const std::string &dotFilePath) const;                               // Save DOT text to file
    bool renderImage(const std::string &dotFile, const std::string &imageFile) const; // Call Graphviz to render image
    bool draw(const std::string &outputImagePath) const;                              // Convenience: save DOT and render image
};

#endif