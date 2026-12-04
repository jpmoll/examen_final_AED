#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

struct Cnode {
    int value;
    int height;
    Cnode* a[2]; // [0]: left, [1]: right
    Cnode(int v) : value(v), height(1) { a[0] = a[1] = nullptr; }
};

class Arbol {
    Cnode* Root = nullptr;

    int getHeight(Cnode* n) { return n ? n->height : 0; }
    int getBalance(Cnode* n) { return n ? getHeight(n->a[0]) - getHeight(n->a[1]) : 0; }
    void update(Cnode* n) { n->height = 1 + max(getHeight(n->a[0]), getHeight(n->a[1])); }

    Cnode* rotateRight(Cnode* y) {
        Cnode* x = y->a[0];
        Cnode* T = x->a[1];
        x->a[1] = y;
        y->a[0] = T;
        update(y);
        update(x);
        return x;       // x es la nueva raíz de este subárbol; el llamador debe enlazarla
    }

    Cnode* rotateLeft(Cnode* x) {
        Cnode* y = x->a[1];
        Cnode* T = y->a[0];
        y->a[0] = x;
        x->a[1] = T;
        update(x);
        update(y);
        return y;
    }

    Cnode* insert(Cnode* node, int v) {
        if (!node) return new Cnode(v);
        if (v < node->value)      node->a[0] = insert(node->a[0], v);
        else if (v > node->value) node->a[1] = insert(node->a[1], v);
        else return node;                     // sin duplicados

        update(node);                         // 1) recalcular altura al regresar
        int balance = getBalance(node);       // 2) revisar balance

        if (balance > 1 && v < node->a[0]->value)  return rotateRight(node);        // LL
        if (balance < -1 && v > node->a[1]->value) return rotateLeft(node);         // RR
        if (balance > 1 && v > node->a[0]->value) {                                 // LR
            node->a[0] = rotateLeft(node->a[0]);
            return rotateRight(node);
        }
        if (balance < -1 && v < node->a[1]->value) {                                // RL
            node->a[1] = rotateRight(node->a[1]);
            return rotateLeft(node);
        }
        return node;
    }

    // Revisa el balance mirando a los hijos (al eliminar no sirve comparar con v)
    Cnode* rebalance(Cnode* node) {
        update(node);
        int balance = getBalance(node);

        if (balance > 1) {                              // pesa la izquierda
            if (getBalance(node->a[0]) < 0)             // LR
                node->a[0] = rotateLeft(node->a[0]);
            return rotateRight(node);                   // LL
        }
        if (balance < -1) {                             // pesa la derecha
            if (getBalance(node->a[1]) > 0)             // RL
                node->a[1] = rotateRight(node->a[1]);
            return rotateLeft(node);                    // RR
        }
        return node;
    }

    Cnode* remove(Cnode* node, int v) {
        if (!node) return nullptr;                      // no estaba

        // 1) buscar el nodo
        if (v < node->value)      node->a[0] = remove(node->a[0], v);
        else if (v > node->value) node->a[1] = remove(node->a[1], v);
        else if (!node->a[0] || !node->a[1]) {          // 2) 0 o 1 hijo
            Cnode* hijo = node->a[0] ? node->a[0] : node->a[1];
            delete node;
            return hijo;                                // el hijo ocupa su lugar
        }
        else {                                          // 3) 2 hijos
            Cnode* suc = node->a[1];                    // sucesor: el menor de la derecha
            while (suc->a[0]) suc = suc->a[0];
            node->value = suc->value;                   // copiar su valor
            node->a[1] = remove(node->a[1], suc->value); // y borrar el sucesor
        }

        return rebalance(node);                         // 4) al regresar, balancear
    }

    void destroy(Cnode* n) {
        if (!n) return;
        destroy(n->a[0]);
        destroy(n->a[1]);
        delete n;
    }

    void inorder(Cnode* n) const {
        if (!n) return;
        inorder(n->a[0]);
        cout << n->value << " ";
        inorder(n->a[1]);
    }

    void sideways(Cnode* n, int depth) const {
        if (!n) return;
        sideways(n->a[1], depth + 1);
        cout << string(depth * 8, ' ') << n->value
             << " (h=" << n->height
             << ",b=" << (n->a[0] ? n->a[0]->height : 0) - (n->a[1] ? n->a[1]->height : 0) << ")\n";
        sideways(n->a[0], depth + 1);
    }

    // Devuelve la altura real y comprueba: altura guardada correcta, |balance| <= 1, orden BST
    bool check(Cnode* n, long lo, long hi, int& h) const {
        if (!n) { h = 0; return true; }
        if (n->value <= lo || n->value >= hi) return false;
        int hl, hr;
        if (!check(n->a[0], lo, n->value, hl)) return false;
        if (!check(n->a[1], n->value, hi, hr)) return false;
        h = 1 + max(hl, hr);
        return h == n->height && abs(hl - hr) <= 1;
    }

public:
    Arbol() = default;
    Arbol(const Arbol&) = delete;
    Arbol& operator=(const Arbol&) = delete;
    ~Arbol() { destroy(Root); }

    void Agregar(int v) { Root = insert(Root, v); }

    void Eliminar(int v) { Root = remove(Root, v); }

    bool Buscar(int v) const {
        Cnode* cur = Root;
        while (cur) {
            if (v == cur->value) return true;
            cur = cur->a[v > cur->value];   // false = 0 (izq), true = 1 (der)
        }
        return false;
    }

    void print() const { inorder(Root); cout << endl; }
    void mostrar() const { sideways(Root, 0); }
    bool esAVL() const { int h; return check(Root, -(1L << 40), 1L << 40, h); }
};

void caso(const string& nombre, initializer_list<int> vals) {
    Arbol t;
    cout << "=== " << nombre << ": insertar";
    for (int v : vals) { cout << " " << v; t.Agregar(v); }
    cout << "\n";
    t.mostrar();
    cout << (t.esAVL() ? "AVL válido\n\n" : "¡NO es AVL!\n\n");
}

int main() {
    caso("LL", {30, 20, 10});
    caso("RR", {10, 20, 30});
    caso("LR", {30, 10, 20});
    caso("RL", {10, 30, 20});

    // La lista de tu programa original
    Arbol t;
    for (int v : {10, 20, 30, 40, 50, 25, 11, 0, 2, 19, 32, 77, 13, 69, 90, 5, 7, 14}) {
        t.Agregar(v);
        if (!t.esAVL()) { cout << "Falló al insertar " << v << "\n"; return 1; }
    }
    cout << "Tu lista completa, inorder: ";
    t.print();
    t.mostrar();
    cout << (t.esAVL() ? "AVL válido tras cada inserción\n" : "¡NO es AVL!\n");

    cout << "\nBuscar 25: " << (t.Buscar(25) ? "esta" : "no esta") << "\n";
    cout << "Buscar 99: " << (t.Buscar(99) ? "esta" : "no esta") << "\n";

    // hoja, nodo interno, raiz y un valor que no existe
    for (int v : {5, 11, 20, 99}) {
        t.Eliminar(v);
        cout << "\nTras eliminar " << v << " (" << (t.esAVL() ? "AVL valido" : "NO es AVL") << "): ";
        t.print();
    }
    t.mostrar();
    return 0;
}
