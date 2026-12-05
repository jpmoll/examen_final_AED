#include <iostream>
#include <stdexcept>
using namespace std;

// ==

template <class T>
struct Node {
    int x, y;
    T val;
    Node* right;
    Node* down;
    Node(int x, int y, const T& v) : x(x), y(y), val(v), right(nullptr), down(nullptr) {}
};

template <class T> class SMatrix;

template <class T>
struct proxy {
    SMatrix<T>* sm;
    int x, y;
    proxy(SMatrix<T>* s, int x, int y) : sm(s), x(x), y(y) {}
    proxy& operator=(const T& v) { sm->set(x, y, v); return *this; }
    operator T() { return sm->get(x, y); }
};

template <class T>
class SMatrix {
    int rows, cols;
    T def;
    Node<T>** V;
    Node<T>** H;

    void verificar(int x, int y) const {
        if (x < 0 || x >= rows || y < 0 || y >= cols) throw out_of_range("fuera de rango");
    }

    bool findX(int x, int y, Node<T>**& p) {
        verificar(x, y);
        p = &V[x];
        while (*p && (*p)->y < y) p = &((*p)->right);
        return *p && (*p)->y == y;
    }

    bool findY(int x, int y, Node<T>**& p) {
        verificar(x, y);
        p = &H[y];
        while (*p && (*p)->x < x) p = &((*p)->down);
        return *p && (*p)->x == x;
    }

public:
    SMatrix(int rows, int cols, const T& def = T()) : rows(rows), cols(cols), def(def) {
        V = new Node<T>*[rows]();
        H = new Node<T>*[cols]();
    }
    ~SMatrix() {
        for (int i = 0; i < rows; i++)
            for (Node<T>* n = V[i]; n; ) { Node<T>* sig = n->right; delete n; n = sig; }
        delete[] V; delete[] H;
    }
    SMatrix(const SMatrix&) = delete;
    SMatrix& operator=(const SMatrix&) = delete;

    bool insert(int x, int y, const T& val) {
        Node<T> **px, **py;
        if (findX(x, y, px)) return false;
        findY(x, y, py);
        Node<T>* n = new Node<T>(x, y, val);
        n->right = *px; *px = n;
        n->down  = *py; *py = n;
        return true;
    }

    bool remove(int x, int y) {
        Node<T> **px, **py;
        if (!findX(x, y, px)) return false;
        findY(x, y, py);
        Node<T>* t = *px;
        *px = t->right;
        *py = t->down;
        delete t;
        return true;
    }

    void set(int x, int y, const T& val) {
        Node<T>** p;
        if (findX(x, y, p)) {
            if (val == def) remove(x, y);
            else (*p)->val = val;
        } else if (!(val == def)) {
            insert(x, y, val);
        }
    }

    T get(int x, int y) {
        Node<T>** p;
        return findX(x, y, p) ? (*p)->val : def;
    }

    proxy<T> operator()(int x, int y) { return proxy<T>(this, x, y); }

    int almacenados() const {
        int c = 0;
        for (int i = 0; i < rows; i++) for (Node<T>* n = V[i]; n; n = n->right) c++;
        return c;
    }
};

// ==

int main() {
    SMatrix<int> S(3, 3);
    S.set(0, 0, 5);
    S.set(0, 2, 7);
    S(1, 1) = 2;
    S(2, 0) = 9;
    int a = S(1, 1);
    cout << a << " " << S.get(0, 2) << " " << S(2, 2) << "\n";
    cout << "almacenados: " << S.almacenados() << "\n";

    S.set(0, 0, 6);
    S(1, 1) = 0;
    S(2, 2) = 0;
    cout << S.get(0, 0) << " almacenados: " << S.almacenados() << "\n";

    cout << boolalpha << S.insert(2, 0, 1) << " " << S.remove(1, 1) << "\n";

    try { S(3, 3) = 1; }
    catch (const out_of_range& e) { cout << "error: " << e.what() << "\n"; }
    return 0;
}
