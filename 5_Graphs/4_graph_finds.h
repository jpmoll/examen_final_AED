#pragma once

#include "01_graph.h"
#include <queue>
#include <algorithm>

template<typename N, typename E>
class graph_finds : public Graph<N,E>
{
private:

    vector<vector<int>> siguiente;

public:
    graph_finds(bool dir = false) : Graph<N,E>(dir) {}

    vector<int> findPath(int from, int to);
    void        precalcAllPaths();
    vector<int> findPathFromPreCalc(int from, int to);
};

template<typename N, typename E>
vector<int> graph_finds<N,E>::findPath(int from, int to)
{
    this->validateVertex(from);  this->validateVertex(to);

    vector<int> path;

    vector<bool> visited(this->numVertices, false);
    vector<int>  prev(this->numVertices, -1);
    queue<int>   q;

    visited[from] = true;
    q.push(from);

    while (!q.empty())
    {
        int u = q.front();
        q.pop();

        if (u == to) break;

        for (auto& e : this->nodes[u].edges)
        {
            int v = e.to;

            if (!visited[v])
            {
                visited[v] = true;
                prev[v]    = u;
                q.push(v);
            }
        }
    }

    if (from != to && prev[to] == -1)
        return path;

    for (int at = to; at != -1; at = prev[at])
        path.push_back(at);

    reverse(path.begin(), path.end());
    return path;
}


template<typename N, typename E>
void graph_finds<N,E>::precalcAllPaths()
{
    int n = this->numVertices;
    siguiente.assign(n, vector<int>(n, -1));

    for (int src = 0; src < n; src++)
    {
        vector<bool> visited(n, false);
        vector<int>  prev(n, -1);
        queue<int>   q;

        visited[src] = true;
        q.push(src);

        while (!q.empty())
        {
            int u = q.front();
            q.pop();

            for (auto& e : this->nodes[u].edges)
            {
                int v = e.to;
                if (!visited[v])
                {
                    visited[v] = true;
                    prev[v]    = u;
                    q.push(v);
                }
            }
        }

        for (int dst = 0; dst < n; dst++)
        {
            if (dst == src)
            {
                siguiente[src][dst] = src;
                continue;
            }

            if (prev[dst] == -1)
                continue;

            int paso = dst;
            while (prev[paso] != src)
                paso = prev[paso];

            siguiente[src][dst] = paso;
        }
    }
}


template<typename N, typename E>
vector<int> graph_finds<N,E>::findPathFromPreCalc(int from, int to)
{
    this->validateVertex(from);  this->validateVertex(to);

    vector<int> path;

    if (siguiente.empty())
        return path;

    if (siguiente[from][to] == -1)
        return path;

    int actual = from;
    path.push_back(actual);

    while (actual != to)
    {
        actual = siguiente[actual][to];
        path.push_back(actual);
    }

    return path;
}
