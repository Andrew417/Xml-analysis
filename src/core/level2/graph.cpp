#include <iostream>
#include "graph.h"

// === UserNode Class ===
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


// Default constructor from an integer for max number of vertices
Graph::Graph(int maxVertices)
{
    this->maxVertices = maxVertices;
    currentVertices = 0;
    //vertices = new UserNode[maxVertices];
    vertices.reserve(maxVertices);
    marks = new bool[maxVertices]{0};

    // Create a 2D dynamic array
    followerMatrix = new int *[maxVertices];
    for (int i = 0; i < maxVertices; i++)
        followerMatrix[i] = new int[maxVertices];
}
// Constructor from a given UserNode vector
// Creates a full graph with its connections
Graph::Graph(std::vector<UserNode> &myVector)
{
    vertices = myVector;
    maxVertices = myVector.size();
    currentVertices = 0;
    marks = new bool[maxVertices]{0};

    // Create a 2D dynamic array
    followerMatrix = new int *[maxVertices];
    for (int i = 0; i < maxVertices; i++)
        followerMatrix[i] = new int[maxVertices];

    extractVertices();
}
// Deconstructor
/*
Graph::~Graph()
{
    makeEmpty();
    delete[] vertices;
    delete[] marks;

    for (int i = 0; i < maxVertices; i++)
        delete[] followerMatrix[i];

    delete[] followerMatrix;
}
    */
//========================================================

// === Methods ===

// Extract vertices from the vertices vector
void Graph::extractVertices()
{   //O(n)
    for (UserNode& u : vertices)
        addVertex(u);
}
// Extract connections from the vertices vector
void Graph::extractfollowerMatrix()
{   // O(n^2)
    for (UserNode u : vertices)
    {
        for (int id : u.getFollowers())
            addEdge(u, vertices[id-1]);
    }
}

// Empty the graph
void Graph::makeEmpty()
{
    if (isEmpty())
        return;

    clearMarks();
    for (int i = 0; i < maxVertices; i++)
    {
        for (int j = 0; j < maxVertices; j++)
            followerMatrix[i][j] = NULL_EDGE;
    }

    currentVertices = 0;
}
// Checks if the graph is empty
bool Graph::isEmpty() const
{
    return currentVertices == 0;
}
// Checks if the graph is empty
bool Graph::isFull() const
{
    return currentVertices == maxVertices;
}

// === Expandsion ===

// Add a vertex to the graph
void Graph::addVertex(UserNode v)
{
    // Edge Case
    if (isFull())
        return;

    // Add vertix to list of vertices
    vertices[currentVertices] = v;
    currentVertices++;

    // Initialize all followerMatrix to zero
    int newIndex = currentVertices - 1;
    for (int index = 0; index < maxVertices; index++)
    {
        followerMatrix[newIndex][index] = NULL_EDGE; // Row
        followerMatrix[index][newIndex] = NULL_EDGE; // Column
    }
}
// Add a connection between two vertices
void Graph::addEdge(UserNode startVertex, UserNode endVertex)
{
    int startIndex = findIndex(startVertex);
    int endIndex = findIndex(endVertex);

    if (startIndex == -1 || endIndex == -1)
        return;

    followerMatrix[startIndex][endIndex] = 1;
    // For Undirected Graph
    // followerMatrix[endIndex][startIndex] = weight;
}

// Simple array searching, O(n)
int Graph::findIndex(UserNode &v) const
{
    for (int i = 0; i < currentVertices; i++)
    {
        if (vertices[i] == v)
            return i;
    }
    return -1;
}

// === Traversal ===

// This method explores the node to find its neighbours
void Graph::getToVertices(UserNode v, std::queue<UserNode> &q)
{
    int vertexIndex = findIndex(v);
    if (vertexIndex == -1)
        return;

    for (int i = 0; i < currentVertices; i++)
    {
        if (followerMatrix[vertexIndex][i] != NULL_EDGE)
            q.push(vertices[i]);
    }
}

// === Marking ===

// Reset all the markings
void Graph::clearMarks()
{
    for (int i = 0; i < maxVertices; i++)
        marks[i] = false;
}
// Mark a vertex as visited
void Graph::markVertex(UserNode v)
{
    if (isMarked(v))
        return;

    int i = findIndex(v);
    if (i == -1)
        return;
    marks[i] = true;
}
// Checks if a vertex is marked
bool Graph::isMarked(UserNode v) const
{
    int i = findIndex(v);
    if (i == -1)
        return false;

    return marks[i];
}