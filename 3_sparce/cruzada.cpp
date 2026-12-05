#include <stdexcept>
using namespace std;

template <typename T>
struct Node {
    T val;
    int x, y;
    Node* down;
    Node* right;

    Node(int x, int y, const T& val) : val(val), x(x), y(y), down(nullptr), right(nullptr) {}
};

template <typename T> class SMatrix;

template <typename T>
struct proxy {
    SMatrix<T>* sm;
    int x, y;
    proxy(SMatrix<T>* s, int x, int y) : sm(s), x(x), y(y) {}
    proxy& operator=(const T& v) { sm->set(x, y, v); return *this; }
    operator T() { return sm->get(x, y); }
};

template <typename T>
class SMatrix {
    int rows, cols;
    T defaultVal;
    Node<T>** V;
    Node<T>** H;

    void fuera_limites(int x, int y) const {
        if (x < 0 || x >= rows || y < 0 || y >= cols)
            throw out_of_range("Indice fuera de rango");
    }

    bool find_X(int x, int y, Node<T>**& p) const {
        fuera_limites(x, y);
        p = &V[x];
        while (*p && (*p)->y < y) p = &((*p)->right);
        return *p && (*p)->y == y;
    }

    bool find_Y(int x, int y, Node<T>**& p) const {
        fuera_limites(x, y);
        p = &H[y];
        while (*p && (*p)->x < x) p = &((*p)->down);
        return *p && (*p)->x == x;
    }

    void insertNode(int x, int y, const T& val) {
        Node<T>** px;
        Node<T>** py;
        find_X(x, y, px);
        find_Y(x, y, py);

        Node<T>* nuevo = new Node<T>(x, y, val);
        nuevo->right = *px;  *px = nuevo;
        nuevo->down  = *py;  *py = nuevo;
    }

    void removeNode(int x, int y) {
        Node<T>** px;
        Node<T>** py;
        if (!find_X(x, y, px)) return;
        find_Y(x, y, py);

        Node<T>* temp = *px;
        *px = temp->right;
        *py = temp->down;
        delete temp;
    }

public:
    SMatrix(int rows, int cols, const T& defaultVal = T())
    : rows(rows), cols(cols), defaultVal(defaultVal) {
        V = new Node<T>*[rows]();
        H = new Node<T>*[cols]();
    }

    ~SMatrix() {
        for (int i = 0; i < rows; ++i) {
            Node<T>* n = V[i];
            while (n) {
                Node<T>* sig = n->right;
                delete n;
                n = sig;
            }
        }
        delete[] V;
        delete[] H;
    }

    SMatrix(const SMatrix&) = delete;
    SMatrix& operator=(const SMatrix&) = delete;

    bool filaVacia(int x) const    { return V[x] == nullptr; }
    bool columnaVacia(int y) const { return H[y] == nullptr; }

    T get(int x, int y) const {
        Node<T>** p;
        if (find_X(x, y, p)) return (*p)->val;
        return defaultVal;
    }

    void set(int x, int y, const T& val) {
        Node<T>** p;
        bool existe = find_X(x, y, p);

        if (existe && val != defaultVal)       (*p)->val = val;
        else if (!existe && val != defaultVal) insertNode(x, y, val);
        else if (existe && val == defaultVal)  removeNode(x, y);
    }

    proxy<T> operator()(int x, int y) { return proxy<T>(this, x, y); }
};
