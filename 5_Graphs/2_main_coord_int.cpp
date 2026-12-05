#include "01_graph.h"

struct Coord
{
    float x;
    float y;
};

ostream& operator<<(ostream& os, const Coord& c)
{
    os << "[" << c.x << "," << c.y << "]";
    return os;
}

int main()
{
    Graph<Coord, int> g;

    int a = g.addNode({0, 0});
    int b = g.addNode({3, 4});
    int c = g.addNode({6, 0});
    int d = g.addNode({3, -4});

    g.addEdge(a, b, 5);
    g.addEdge(a, d, 5);
    g.addEdge(b, c, 5);
    g.addEdge(d, c, 5);

    cout << "Initial:\n";
    g.print();

    cout << "\nhasEdge(a, b): " << g.hasEdge(a, b) << "\n";
    cout << "hasEdge(b, d): " << g.hasEdge(b, d) << "\n";

    g.removeEdge(a, b);
    cout << "\nAfter removeEdge(a, b):\n";
    g.print();

    cout << "hasEdge(a, b): " << g.hasEdge(a, b) << "\n";

    g.removeNode(d);
    cout << "\nAfter removeNode(d):\n";
    g.print();

    cout << "\nvertexCount: " << g.vertexCount() << "\n";

    return 0;
}
