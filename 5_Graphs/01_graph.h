#pragma once

#include <iostream>
#include <vector>
#include <list>
#include <cassert>
using namespace std;

template<typename E>
class Edge
{
public:
    int from;
    int to;
    E   data;

    Edge(int f, int t, E d)
    {
        from = f;
        to   = t;
        data = d;
    }
};

template<typename N, typename E>
class Node
{
public:
    int           index;
    N             data;
    list<Edge<E>> edges;

    Node(int i, N d)
    {
        index = i;
        data  = d;
    }

    void addEdge(int to, E d)
    {
        edges.push_back(Edge<E>(index, to, d));
    }

    void removeEdge(int to)
    {
        for (auto it = edges.begin(); it != edges.end(); ++it)
        {
            if (it->to == to) { edges.erase(it); break; }
        }
    }

    bool hasEdge(int to)
    {
        for (auto& e : edges)
            if (e.to == to) return true;
        return false;
    }
};

template<typename N, typename E>
class Graph
{
protected:
    int numVertices;
    bool directed;
    vector<Node<N,E>> nodes;

public:
    Graph(bool dir = false);

    int         addNode(N data);
    void        addEdge(int u, int v, E data);
    bool        hasEdge(int u, int v);
    void        removeEdge(int u, int v);
    Node<N,E>&  getNode(int u);
    int         vertexCount();
    void        print();
    void        removeNode(int u);

protected:
    void validateVertex(int u);
};

template<typename N, typename E>
Graph<N,E>::Graph(bool dir)
{
    numVertices = 0;
    directed    = dir;
}

template<typename N, typename E>
int Graph<N,E>::addNode(N data)
{
    nodes.push_back(Node<N,E>(numVertices, data));
    numVertices++;
    return numVertices - 1;
}

template<typename N, typename E>
void Graph<N,E>::addEdge(int u, int v, E data)
{
    validateVertex(u);  validateVertex(v);
    nodes[u].addEdge(v, data);
    if (!directed)
        nodes[v].addEdge(u, data);
}

template<typename N, typename E>
bool Graph<N,E>::hasEdge(int u, int v)
{
    validateVertex(u);  validateVertex(v);
    return nodes[u].hasEdge(v);
}

template<typename N, typename E>
void Graph<N,E>::removeEdge(int u, int v)
{
    validateVertex(u);  validateVertex(v);
    nodes[u].removeEdge(v);
    if (!directed)
        nodes[v].removeEdge(u);
}

template<typename N, typename E>
Node<N,E>& Graph<N,E>::getNode(int u)
{
    validateVertex(u);
    return nodes[u];
}

template<typename N, typename E>
int Graph<N,E>::vertexCount()
{
    return numVertices;
}

template<typename N, typename E>
void Graph<N,E>::print()
{
    for (int u = 0; u < numVertices; u++)
    {
        cout << nodes[u].data << " ->";
        for (auto& e : nodes[u].edges)
            cout << " " << nodes[e.to].data << "(" << e.data << ")";
        cout << "\n";
    }
}

template<typename N, typename E>
void Graph<N,E>::removeNode(int u)
{
    validateVertex(u);

    for (int i = 0; i < numVertices; i++)
    {
        if (i == u) continue;
        for (auto it = nodes[i].edges.begin(); it != nodes[i].edges.end(); )
        {
            if (it->to == u)
                it = nodes[i].edges.erase(it);
            else
            {
                if (it->to > u)
                    it->to--;
                ++it;
            }
        }
    }

    nodes.erase(nodes.begin() + u);
    numVertices--;

    for (int i = u; i < numVertices; i++)
        nodes[i].index = i;
}

template<typename N, typename E>
void Graph<N,E>::validateVertex(int u)
{
    assert(u >= 0 && u < numVertices);
}
