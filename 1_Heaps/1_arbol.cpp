#include <iostream>
#include <vector>
#include <queue>
using namespace std;

const int H = 2;      // [2] [3]

template <typename T>
struct Min {
    bool operator()(const T& a, const T& b) const { return a < b; }
};

template <typename T>
struct Max {
    bool operator()(const T& a, const T& b) const { return a > b; }
};

template <typename T>
struct Node {
    T value;
    Node* left;
    // Node* mid;     // [3]
    Node* right;
    Node(const T& v) : value(v), left(nullptr), right(nullptr) {}                     // [2]
    // Node(const T& v) : value(v), left(nullptr), mid(nullptr), right(nullptr) {}    // [3]
};

template <typename T, typename Comp = Min<T>>
class Heap {
    Node<T>* root;
    size_t n;
    Comp comp;

    // Devuelve el hijo numero j (0 = el de mas a la izquierda)
    Node<T>*& hijo(Node<T>* t, int j) {
        if (j == 0) return t->left;
        // if (j == 1) return t->mid;   // [3]
        return t->right;
    }

    vector<int> ruta(size_t i) {
        vector<int> r;
        while (i > 0) {
            r.insert(r.begin(), (i - 1) % H);  // que hijo soy
            i = (i - 1) / H;                   // subo a mi padre
        }
        return r;
    }

    void destroy(Node<T>* t) {
        if (!t) return;
        for (int j = 0; j < H; j++) destroy(hijo(t, j));
        delete t;
    }

public:
    Heap() : root(nullptr), n(0) {}
    ~Heap() { destroy(root); }
    Heap(const Heap&) = delete;
    Heap& operator=(const Heap&) = delete;

    bool empty() const { return n == 0; }
    size_t size() const { return n; }


    const T& top() const { return root->value; }

    void push(const T& x) {
        vector<Node<T>*> camino;
        Node<T>** p = &root;
        for (int j : ruta(n)) {
            camino.push_back(*p);
            p = &hijo(*p, j);
        }
        *p = new Node<T>(x);
        camino.push_back(*p);
        n++;

        for (size_t i = camino.size() - 1; i > 0; i--) {
            if (comp(camino[i]->value, camino[i - 1]->value))
                swap(camino[i]->value, camino[i - 1]->value);
            else
                break;
        }
    }

    bool pop() {
        if (empty()) return false;

        // 1. Ultimo nodo
        Node<T>** p = &root;
        for (int j : ruta(n - 1)) p = &hijo(*p, j);

        // 2. Copiar valor
        root->value = (*p)->value;
        delete *p;
        *p = nullptr;
        n--;

        // 3. SWAP
        Node<T>* cur = root;
        while (cur) {
            Node<T>* best = cur;
            for (int j = 0; j < H; j++) {
                Node<T>* h = hijo(cur, j);
                if (h && comp(h->value, best->value)) best = h;
            }
            if (best == cur) break;
            swap(best->value, cur->value);
            cur = best;
        }
        return true;
    }

    void print() {
        if (!root) { cout << "(vacio)" << endl; return; }
        queue<Node<T>*> q;
        q.push(root);
        size_t level = 1, count = 0;
        while (!q.empty()) {
            Node<T>* t = q.front(); q.pop();
            cout << t->value << " ";
            for (int j = 0; j < H; j++)
                if (hijo(t, j)) q.push(hijo(t, j));
            if (++count == level) { cout << "| "; level *= H; count = 0; }
        }
        cout << endl;
    }
};

int main() {
    int datos[] = {55, 42, 61, 11, 44, 57, 68, 58};

    Heap<int, Min<int>> minH;
    Heap<int, Max<int>> maxH;
    for (int x : datos) { minH.push(x); maxH.push(x); }

    cout << "Min-heap (por niveles): "; minH.print();
    cout << "Max-heap (por niveles): "; maxH.print();

    cout << "\nExtrayendo todo del min-heap: ";
    while (!minH.empty()) { cout << minH.top() << " "; minH.pop(); }

    cout << "\nExtrayendo todo del max-heap: ";
    while (!maxH.empty()) { cout << maxH.top() << " "; maxH.pop(); }
    cout << endl;

    return 0;
}
