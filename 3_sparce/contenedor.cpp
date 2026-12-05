#include <iostream>
#include <forward_list>
#include <iterator>
#include <stdexcept>
using namespace std;

// ====

template <class T> class SparseMatrix;

template <class T>
struct Node {
    int x, y;
    T valor;
    Node(int x, int y, T v) : x(x), y(y), valor(v) {}
};

template <class T>
struct proxy {
    SparseMatrix<T>* sm;
    int x, y;
    proxy(SparseMatrix<T>* s, int x, int y) : sm(s), x(x), y(y) {}

    proxy& operator=(const T& v) { sm->set(v, x, y); return *this; }
    operator T() { return sm->get(x, y); }
};

template <class T>
class SparseMatrix {
    typedef typename forward_list<Node<T>>::iterator It;

    forward_list<Node<T>> SM;
    int mapa_x, mapa_y;

    void verificar(int x, int y) const {
        if (x < 0 || y < 0 || x >= mapa_x || y >= mapa_y)
            throw out_of_range("coords fuera del mapa");
    }

    bool buscar(int x, int y, It& prev) {
        prev = SM.before_begin();
        for (It it = SM.begin(); it != SM.end(); prev = it, ++it)
            if (it->x == x && it->y == y) return true;
        return false;
    }

public:
    SparseMatrix(int mx, int my) : mapa_x(mx), mapa_y(my) {} 

    void set(const T& val, int x, int y) {
        verificar(x, y);
        It prev;
        if (buscar(x, y, prev)) {
            if (val == T()) SM.erase_after(prev);
            else next(prev)->valor = val;
        } else if (!(val == T())) {
            SM.push_front(Node<T>(x, y, val));
        }
    }

    T get(int x, int y) {
        verificar(x, y);
        It prev;
        return buscar(x, y, prev) ? next(prev)->valor : T();
    }

    proxy<T> operator()(int x, int y) { return proxy<T>(this, x, y); }

    int almacenados() { return distance(SM.begin(), SM.end()); }   // (solo para las pruebas)
};

// ===

int main() {
    SparseMatrix<int> S(3, 3);
    S.set(5, 1, 1);
    S.set(7, 0, 2);
    S(2, 2) = 9;
    int a = S(1, 1);
    cout << a << " " << S.get(0, 2) << " " << S(2, 2) << " " << S(0, 0) << "\n";
    cout << "almacenados: " << S.almacenados() << "\n";

    S(1, 1) = 0;
    S(0, 0) = 0;
    cout << "almacenados: " << S.almacenados() << "\n";

    try { S(3, 3) = 1; }
    catch (const out_of_range& e) { cout << "error: " << e.what() << "\n"; }
    return 0;
}
