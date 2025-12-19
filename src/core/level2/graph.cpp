#include <iostream>
#include "graph.h"

// Default constructor from an integer for max number of vertices
Graph::Graph(int maxVertices)
{
    this->maxVertices = maxVertices;
    currentVertices = 0;
    // vertices = new UserNode[maxVertices];
    // vertices.reserve(maxVertices);
    marks = new bool[maxVertices]{false};

    // Create a 2D dynamic array
    adjacencyMatrix = new int *[maxVertices];
    for (int i = 0; i < maxVertices; i++)
    {
        adjacencyMatrix[i] = new int[maxVertices];
        for (int j = 0; j < maxVertices; j++)
        {
            adjacencyMatrix[i][j] = NULL_EDGE;
        }
    }
}

// Constructor from a given UserNode vector
// Creates a full graph with its connections
Graph::Graph(std::vector<UserNode *> &myVector)
{
    vertices = myVector;
    maxVertices = myVector.size();
    currentVertices = myVector.size();
    marks = new bool[maxVertices]{false};

    // Create a 2D dynamic array
    adjacencyMatrix = new int *[maxVertices];
    for (int i = 0; i < maxVertices; i++)
    {
        adjacencyMatrix[i] = new int[maxVertices];
        for (int j = 0; j < maxVertices; j++)
        {
            adjacencyMatrix[i][j] = NULL_EDGE;
        }
    }

    // Build the graph from user following relationships
    buildFromUserFollowing();
}

// Deconstructor
/*
Graph::~Graph()
{
    makeEmpty();
    // Note: We don't delete UserNode objects here as they might be owned elsewhere
    delete[] marks;

    for (int i = 0; i < maxVertices; i++) {
        delete[] adjacencyMatrix[i];
    }
    delete[] adjacencyMatrix;

}
    */
//========================================================

// === Methods ===

/*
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
*/

// Empty the graph
void Graph::makeEmpty()
{
    if (isEmpty())
        return;

    clearMarks();
    for (int i = 0; i < maxVertices; i++)
    {
        for (int j = 0; j < maxVertices; j++)
            adjacencyMatrix[i][j] = NULL_EDGE;
    }

    currentVertices = 0;
    vertices.clear();
}

// Checks if the graph is empty
bool Graph::isEmpty() const
{
    return currentVertices == 0;
}

// Checks if the graph is empty
bool Graph::isFull() const
{
    return currentVertices >= maxVertices;
}

//=== Vertex Operations ===

// Add a vertex to the graph
void Graph::addVertex(UserNode *v)
{
    if (isFull())
    {
        std::cout << "Graph is full, cannot add more vertices." << std::endl;
        return;
    }

    vertices.push_back(v);
    currentVertices++;
}

// Find index of vertex (Simple array searching), O(n)
int Graph::findIndex(UserNode *v) const
{
    for (int i = 0; i < currentVertices; i++)
    {
        if (vertices[i]->getId() == v->getId())
        {
            return i;
        }
    }
    return -1;
}

// Get vertex by user ID
UserNode *Graph::getVertexById(int id) const
{
    for (UserNode *user : vertices)
    {
        if (user->getId() == id)
        {
            return user;
        }
    }
    return nullptr;
}

//=== Edge Operations ===

// Add directed edge
void Graph::addEdge(UserNode *startVertex, UserNode *endVertex)
{
    int startIndex = findIndex(startVertex);
    int endIndex = findIndex(endVertex);

    if (startIndex == -1 || endIndex == -1)
    {
        std::cout << "Cannot add edge: vertex not found." << std::endl;
        return;
    }

    adjacencyMatrix[startIndex][endIndex] = 1;
}

// Build graph from user following lists

// In graph.cpp, update buildFromUserFollowing():

// Build graph from user relationships (inferred from followers)
void Graph::buildFromUserFollowing() {
    // For each user, add edges based on follower relationships
    for (int i = 0; i < currentVertices; i++) {
        UserNode* user = vertices[i];
        std::vector<int> followers = user->getFollowers();
        
        // If user A has user B as a follower, then B follows A
        // So we need to add edge from B to A
        for (int followerId : followers) {
            UserNode* follower = getVertexById(followerId);
            if (follower) {
                int followerIndex = findIndex(follower);
                if (followerIndex != -1) {
                    // Edge: follower -> user (follower follows user)
                    adjacencyMatrix[followerIndex][i] = 1;
                }
            }
        }
        
        // Also check if there are explicit following relationships
        std::vector<int> following = user->getFollowing();
        for (int followId : following) {
            UserNode* followedUser = getVertexById(followId);
            if (followedUser) {
                int j = findIndex(followedUser);
                if (j != -1) {
                    adjacencyMatrix[i][j] = 1;
                }
            }
        }
    }
}



/*void Graph::buildFromUserFollowing()
{
    // For each user, add edges to users they follow
    for (int i = 0; i < currentVertices; i++)
    {
        UserNode *user = vertices[i];
        std::vector<int> following = user->getFollowing();

        for (int followId : following)
        {
            UserNode *followedUser = getVertexById(followId);
            if (followedUser)
            {
                int j = findIndex(followedUser);
                if (j != -1)
                {
                    adjacencyMatrix[i][j] = 1;
                }
            }
        }
    }
}*/

// Check if edge exists
bool Graph::hasEdge(UserNode *from, UserNode *to) const
{
    int fromIndex = findIndex(from);
    int toIndex = findIndex(to);

    if (fromIndex == -1 || toIndex == -1)
    {
        return false;
    }

    return adjacencyMatrix[fromIndex][toIndex] != NULL_EDGE;
}

//=== Graph Analysis ===

std::vector<UserNode *> Graph::getFollowers(UserNode *user) const
{
    std::vector<UserNode *> followers;
    int userIndex = findIndex(user);

    if (userIndex == -1)
        return followers;

    // Find all users who follow this user (incoming edges)
    for (int i = 0; i < currentVertices; i++)
    {
        if (adjacencyMatrix[i][userIndex] != NULL_EDGE)
        {
            followers.push_back(vertices[i]);
        }
    }

    return followers;
}

std::vector<UserNode *> Graph::getFollowing(UserNode *user) const
{
    std::vector<UserNode *> following;
    int userIndex = findIndex(user);

    if (userIndex == -1)
        return following;

    // Find all users this user follows (outgoing edges)
    for (int j = 0; j < currentVertices; j++)
    {
        if (adjacencyMatrix[userIndex][j] != NULL_EDGE)
        {
            following.push_back(vertices[j]);
        }
    }

    return following;
}

int Graph::getInDegree(UserNode *user) const
{
    return getFollowers(user).size();
}

int Graph::getOutDegree(UserNode *user) const
{
    return getFollowing(user).size();
}

//=== Traversal ===

void Graph::getAdjacentVertices(UserNode *v, std::queue<UserNode *> &q)
{
    int vertexIndex = findIndex(v);
    if (vertexIndex == -1)
        return;

    for (int i = 0; i < currentVertices; i++)
    {
        if (adjacencyMatrix[vertexIndex][i] != NULL_EDGE)
            q.push(vertices[i]);
    }
}

std::vector<UserNode *> Graph::BFS(UserNode *start)
{
    if (!start)
        return {};

    clearMarks();
    std::vector<UserNode *> result;
    std::queue<UserNode *> q;

    q.push(start);
    markVertex(start);

    while (!q.empty())
    {
        UserNode *current = q.front();
        q.pop();
        result.push_back(current);

        std::queue<UserNode *> neighbors;
        getAdjacentVertices(current, neighbors);

        while (!neighbors.empty())
        {
            UserNode *neighbor = neighbors.front();
            neighbors.pop();

            if (!isMarked(neighbor))
            {
                markVertex(neighbor);
                q.push(neighbor);
            }
        }
    }

    return result;
}

// === Marking ===

// Reset all the markings
void Graph::clearMarks()
{
    for (int i = 0; i < maxVertices; i++)
        marks[i] = false;
}

// Mark a vertex as visited
void Graph::markVertex(UserNode *v)
{
    if (isMarked(v))
        return;
    int index = findIndex(v);
    if (index != -1)
    {
        marks[index] = true;
    }
}

// Checks if a vertex is marked
bool Graph::isMarked(UserNode *v) const
{
    int index = findIndex(v);
    if (index == -1)
        return false;

    return marks[index];
}

//=== Project Specific ===

std::vector<Post> Graph::searchPostsByKeyword(const std::string &keyword)
{
    std::vector<Post> results;
    clearMarks(); // reset all visit marks in the graph to ensure we traverse all components

    for (int i = 0; i < currentVertices; i++) // loop through all vertices (users) to handle potentially disconnected graph components
    {
        if (isMarked(vertices[i])) // check if this user hasn't been visited yet, if not start new BFS
            continue;
        
        std::vector<UserNode *> component = BFS(vertices[i]);
        for (UserNode *user : component) // iterate over each user in the BFS-traversed component
        {
            std::vector<Post> userPosts = user->getPosts();
            for (const Post &post : userPosts) // loop through each post of the user
            {
                if (post.body.find(keyword) != std::string::npos)
                    results.push_back(post);
            }
        }
    }

    return results; // Return the collected list of matching posts
}

std::vector<Post> Graph::searchPostsByTopic(const std::string &topic)
{
    std::vector<Post> results;
    clearMarks(); // reset all visit marks in the graph to ensure we traverse all components

    for (int i = 0; i < currentVertices; i++) // loop through all vertices (users) to handle potentially disconnected graph components
    {
        if (isMarked(vertices[i])) // check if this user hasn't been visited yet, if not start new BFS
            continue;

        std::vector<UserNode *> component = BFS(vertices[i]);
        for (UserNode *user : component) // iterate over each user in the BFS-traversed component
        {
            std::vector<Post> userPosts = user->getPosts();
            for (const Post &post : userPosts) // loop through each post of the user
            {
                if (post.topic == topic)
                    results.push_back(post);
            }
        }
    }

    return results; // Return the collected list of matching posts
}

std::vector<UserNode *> Graph::suggestFriends(UserNode *user, int depth)
{
    std::vector<UserNode *> suggestions;
    if (!user)
        return suggestions;

    clearMarks();
    std::queue<std::pair<UserNode *, int>> q; // pair<node, distance>

    q.push({user, 0});
    markVertex(user);

    while (!q.empty())
    {
        auto [current, dist] = q.front();
        q.pop();

        if (dist > 0 && dist <= depth)
        {
            // Don't suggest direct friends (distance 1)
            if (dist > 1)
            {
                suggestions.push_back(current);
            }
        }

        if (dist < depth)
        {
            std::vector<UserNode *> following = getFollowing(current);
            for (UserNode *neighbor : following)
            {
                if (!isMarked(neighbor))
                {
                    markVertex(neighbor);
                    q.push({neighbor, dist + 1});
                }
            }
        }
    }

    return suggestions;
}

std::vector<UserNode *> Graph::getMutualFollowers(UserNode *user1, UserNode *user2)
{
    std::vector<UserNode *> mutual;
    std::vector<UserNode *> followers1 = getFollowers(user1);
    std::vector<UserNode *> followers2 = getFollowers(user2);

    for (UserNode *f1 : followers1)
    {
        for (UserNode *f2 : followers2)
        {
            if (f1->getId() == f2->getId())
            {
                mutual.push_back(f1);
                break;
            }
        }
    }

    return mutual;
}

void Graph::printGraph() const
{
    std::cout << "Graph Representation:" << std::endl;
    std::cout << "Number of users: " << currentVertices << std::endl;
    std::cout << std::endl;

    // Print adjacency matrix
    std::cout << "Adjacency Matrix:" << std::endl;
    std::cout << "    ";
    for (int i = 0; i < currentVertices; i++)
    {
        std::cout << vertices[i]->getId() << " ";
    }
    std::cout << std::endl;

    for (int i = 0; i < currentVertices; i++)
    {
        std::cout << vertices[i]->getId() << " | ";
        for (int j = 0; j < currentVertices; j++)
        {
            std::cout << adjacencyMatrix[i][j] << " ";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;

    // Print user relationships
    std::cout << "User Relationships:" << std::endl;
    for (UserNode *user : vertices)
    {
        std::cout << "User " << user->getId() << " (" << user->getName()
                  << ") follows: ";
        std::vector<UserNode *> following = getFollowing(user);
        for (UserNode *followed : following)
        {
            std::cout << followed->getId() << " ";
        }
        std::cout << std::endl;
    }
}