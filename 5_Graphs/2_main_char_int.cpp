#include "01_graph.h"

int main()
{
    Graph<char, int> g;

    int a = g.addNode('A');
    int b = g.addNode('B');
    int c = g.addNode('C');
    int d = g.addNode('D');

    g.addEdge(a, b, 5);
    g.addEdge(a, c, 3);
    g.addEdge(b, d, 7);
    g.addEdge(c, d, 2);

    cout << "Initial:\n";
    g.print();

    g.removeNode(b);

  cout << "\nAfter removeNode(b):\n";
    g.print();

    return 0;
}
