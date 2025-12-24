#include <iostream>
#include "graph.h"
#include <fstream>
#include <cstdlib>
#include <cstdio>
using namespace std;

// Default constructor from an integer for max number of vertices
Graph::Graph(int maxVertices)
{
    this->maxVertices = maxVertices;
    currentVertices = 0;
    marks = new bool[maxVertices]{false};

    // Create a 2D dynamic array
    adjacencyMatrix = new int *[maxVertices];
    for (int i = 0; i < maxVertices; i++)
    {
        adjacencyMatrix[i] = new int[maxVertices];

        for (int j = 0; j < maxVertices; j++)
            adjacencyMatrix[i][j] = NULL_EDGE;
    }
}

// Constructor from a given UserNode vector
// Creates a full graph with its connections
Graph::Graph(vector<UserNode *> &myVector)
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
            adjacencyMatrix[i][j] = NULL_EDGE;
    }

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

bool Graph::isEmpty() const
{
    return currentVertices == 0;
}

bool Graph::isFull() const
{
    return currentVertices >= maxVertices;
}
//========================================================

//=== Vertex Operations ===

void Graph::addVertex(UserNode *v)
{
    if (isFull())
    {
        cout << "Graph is full, cannot add more vertices." << endl;
        return;
    }

    vertices.push_back(v);
    currentVertices++;
}

int Graph::findIndex(UserNode *v) const
{
    for (int i = 0; i < currentVertices; i++)
    {
        if (vertices[i]->getId() == v->getId())
            return i;
    }
    return -1;
}

UserNode *Graph::getVertexById(int id) const
{
    for (UserNode *user : vertices)
    {
        if (user->getId() == id)
            return user;
    }
    return nullptr;
}
//========================================================

//=== Edge Methods ===

void Graph::addEdge(UserNode *startVertex, UserNode *endVertex)
{
    int startIndex = findIndex(startVertex);
    int endIndex = findIndex(endVertex);

    if (startIndex == -1 || endIndex == -1)
    {
        cout << "Cannot add edge: vertex not found." << endl;
        return;
    }

    adjacencyMatrix[startIndex][endIndex] = 1;
}
//========================================================

// Build graph from user following lists

void Graph::buildFromUserFollowing()
{
    // For each user, add edges based on follower relationships
    for (int i = 0; i < currentVertices; i++)
    {
        UserNode *user = vertices[i];
        vector<int> followers = user->getFollowers();

        // If user A has user B as a follower, then B follows A
        // So we need to add edge from B to A
        for (int followerId : followers)
        {
            UserNode *follower = getVertexById(followerId);
            if (follower)
            {
                int followerIndex = findIndex(follower);
                if (followerIndex != -1)
                    adjacencyMatrix[followerIndex][i] = 1; // Edge: follower -> user (follower follows user)
            }
        }

        // Also check if there are explicit following relationships
        vector<int> following = user->getFollowing();
        for (int followId : following)
        {
            UserNode *followedUser = getVertexById(followId);
            if (followedUser)
            {
                int j = findIndex(followedUser);
                if (j != -1)
                    adjacencyMatrix[i][j] = 1;
            }
        }
    }
}

bool Graph::hasEdge(UserNode *from, UserNode *to) const
{
    int fromIndex = findIndex(from);
    int toIndex = findIndex(to);

    if (fromIndex == -1 || toIndex == -1)
        return false;

    return adjacencyMatrix[fromIndex][toIndex] != NULL_EDGE;
}
//========================================================

//=== Graph Analysis ===

vector<UserNode *> Graph::getFollowers(UserNode *user) const
{
    vector<UserNode *> followers;
    int userIndex = findIndex(user);

    if (userIndex == -1)
        return followers;

    // Find all users who follow this user (incoming edges)
    for (int i = 0; i < currentVertices; i++)
    {
        if (adjacencyMatrix[i][userIndex] != NULL_EDGE)
            followers.push_back(vertices[i]);
    }

    return followers;
}

vector<UserNode *> Graph::getFollowing(UserNode *user) const
{
    vector<UserNode *> following;
    int userIndex = findIndex(user);

    if (userIndex == -1)
        return following;

    // Find all users this user follows (outgoing edges)
    for (int j = 0; j < currentVertices; j++)
    {
        if (adjacencyMatrix[userIndex][j] != NULL_EDGE)
            following.push_back(vertices[j]);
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
//========================================================

//=== Traversal ===

void Graph::getAdjacentVertices(UserNode *v, queue<UserNode *> &q)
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

vector<UserNode *> Graph::BFS(UserNode *start)
{
    if (!start)
        return {};

    clearMarks();
    vector<UserNode *> result;
    queue<UserNode *> q;

    q.push(start);
    markVertex(start);

    while (!q.empty())
    {
        UserNode *current = q.front();
        q.pop();
        result.push_back(current);

        queue<UserNode *> neighbors;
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
//========================================================

// === Marking ===

void Graph::clearMarks()
{
    for (int i = 0; i < maxVertices; i++)
        marks[i] = false;
}

void Graph::markVertex(UserNode *v)
{
    if (isMarked(v))
        return;

    int index = findIndex(v);
    if (index != -1)
        marks[index] = true;
}

bool Graph::isMarked(UserNode *v) const
{
    int index = findIndex(v);
    if (index == -1)
        return false;

    return marks[index];
}

vector<Post> Graph::searchPostsByKeyword(const string &keyword)
{
    vector<Post> results;
    clearMarks(); // reset all visit marks in the graph to ensure we traverse all components

    for (int i = 0; i < currentVertices; i++) // loop through all vertices (users) to handle potentially disconnected graph components
    {
        if (isMarked(vertices[i])) // check if this user hasn't been visited yet, if not start new BFS
            continue;

        vector<UserNode *> component = BFS(vertices[i]);
        for (UserNode *user : component) // iterate over each user in the BFS-traversed component
        {
            vector<Post> userPosts = user->getPosts();
            for (const Post &post : userPosts) // loop through each post of the user
            {
                bool found = post.body.find(keyword) != string::npos;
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
                    results.push_back(post);
            }
        }
    }

    return results; // Return the collected list of matching posts
}

vector<Post> Graph::searchPostsByTopic(const string &topic)
{
    vector<Post> results;
    clearMarks(); // reset all visit marks in the graph to ensure we traverse all components

    for (int i = 0; i < currentVertices; i++) // loop through all vertices (users) to handle potentially disconnected graph components
    {
        if (isMarked(vertices[i])) // check if this user hasn't been visited yet, if not start new BFS
            continue;

        vector<UserNode *> component = BFS(vertices[i]);
        for (UserNode *user : component) // iterate over each user in the BFS-traversed component
        {
            vector<Post> userPosts = user->getPosts();
            for (const Post &post : userPosts) // loop through each post of the user
            {
                // Check if the post contains the searched topic
                for (const string &postTopic : post.topics)
                {
                    if (postTopic == topic)
                    {
                        results.push_back(post);
                        break; // Only add post once even if it has multiple matching topics
                    }
                }
            }
        }
    }

    return results; // Return the collected list of matching posts
}

vector<UserNode *> Graph::suggestFriends(UserNode *user, int depth)
{
    vector<UserNode *> suggestions;
    if (!user)
        return suggestions;

    clearMarks();
    queue<pair<UserNode *, int>> q; // pair<node, distance>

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
                suggestions.push_back(current);
        }

        if (dist < depth)
        {
            vector<UserNode *> following = getFollowing(current);
            for (UserNode *neighbor : following)
            {
                if (isMarked(neighbor))
                    continue;

                markVertex(neighbor);
                q.push({neighbor, dist + 1});
            }
        }
    }

    return suggestions;
}

vector<UserNode *> Graph::getMutualFollowers(UserNode *user1, UserNode *user2)
{
    vector<UserNode *> mutual;
    vector<UserNode *> followers1 = getFollowers(user1);
    vector<UserNode *> followers2 = getFollowers(user2);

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
    cout << "Graph Representation:" << endl;
    cout << "Number of users: " << currentVertices << endl;
    cout << endl;

    // Print adjacency matrix
    cout << "Adjacency Matrix:" << endl;
    cout << "    ";
    for (int i = 0; i < currentVertices; i++)
        cout << vertices[i]->getId() << " ";

    cout << endl;

    for (int i = 0; i < currentVertices; i++)
    {
        cout << vertices[i]->getId() << " | ";
        for (int j = 0; j < currentVertices; j++)
            cout << adjacencyMatrix[i][j] << " ";

        cout << endl;
    }
    cout << endl;

    // Print user relationships
    cout << "User Relationships:" << endl;
    for (UserNode *user : vertices)
    {
        cout << "User " << user->getId() << " (" << user->getName()
             << ") follows: ";

        vector<UserNode *> following = getFollowing(user);

        for (UserNode *followed : following)
            cout << followed->getId() << " ";

        cout << endl;
    }
}

std::string Graph::toDOTFormat() const
{
    std::stringstream dot;

    // DOT graph header - directed graph
    dot << "digraph SocialNetwork {\n";
    dot << "    rankdir=LR;\n"; // Left to right layout
    dot << "    node [shape=circle, style=filled, fillcolor=lightblue];\n";
    dot << "    edge [color=gray];\n\n";

    // Add all vertices (users) as nodes
    dot << "    // Users (Vertices)\n";
    for (UserNode *user : vertices)
    {
        dot << "    " << user->getId()
            << " [label=\"" << user->getName()
            << "\\n(ID: " << user->getId() << ")\"];\n";
    }

    dot << "\n    // Following relationships (Edges)\n";

    // Add edges based on adjacency matrix
    for (int i = 0; i < currentVertices; i++)
    {
        for (int j = 0; j < currentVertices; j++)
        {
            if (adjacencyMatrix[i][j] != NULL_EDGE)
            {
                dot << "    " << vertices[i]->getId()
                    << " -> " << vertices[j]->getId()
                    << ";\n";
            }
        }
    }

    dot << "}\n";
    return dot.str();
}

// Save the DOT representation to a file
bool Graph::saveDOT(const std::string &dotFilePath) const
{
    std::ofstream file(dotFilePath);
    if (!file.is_open())
        return false;

    file << toDOTFormat();
    file.close();
    return true;
}

// Render DOT file to an image using Graphviz `dot`
bool Graph::renderImage(const std::string &dotFile, const std::string &imageFile) const
{
    std::string cmd = "dot -Tjpg -o \"" + imageFile + "\" \"" + dotFile + "\"";
    int rc = std::system(cmd.c_str());
    return rc == 0;
}

// Convenience: write DOT next to output and render it
bool Graph::draw(const std::string &outputImagePath) const
{
    std::string dotFile = outputImagePath + ".dot";

    if (!saveDOT(dotFile))
        return false;

    bool ok = renderImage(dotFile, outputImagePath);

    // attempt to remove temporary dot file (ignore errors)
    std::remove(dotFile.c_str());

    return ok;
}
