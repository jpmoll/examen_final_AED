#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>
#include <vector>

template <typename T>
struct Node {
    T value;
    Node* left;
    Node* right;
    Node(const T& v) : value(v), left(nullptr), right(nullptr) {}
};

// Crea un arbol binario de busqueda balanceado con los valores ini..fin
Node<int>* construir(int ini, int fin)
{
    if (ini > fin) return nullptr;
    int mid = ini + (fin - ini) / 2;
    Node<int>* n = new Node<int>(mid);
    n->left  = construir(ini, mid - 1);
    n->right = construir(mid + 1, fin);
    return n;
}

void destruir(Node<int>* n)
{
    if (!n) return;
    destruir(n->left);
    destruir(n->right);
    delete n;
}

// Suma normal, sin hilos
long long suma(const Node<int>* n)
{
    if (!n) return 0;
    return n->value + suma(n->left) + suma(n->right);
}

long long ThreadingTreeSum(const Node<int>* root, int nhilos)
{
    if (!root) return 0;

    // 1. Bajar por niveles hasta tener suficientes subarboles (tareas)
    std::vector<const Node<int>*> tareas = {root};
    long long arriba = 0;   // suma de los nodos que quedan por encima
    size_t i = 0;           // tareas[i..] son las pendientes
    while (i < tareas.size() && tareas.size() - i < (size_t)nhilos * 4) {
        const Node<int>* n = tareas[i++];
        arriba += n->value;
        if (n->left)  tareas.push_back(n->left);
        if (n->right) tareas.push_back(n->right);
    }

    // 2. Cada hilo toma subarboles hasta que no queden
    std::atomic<size_t> siguiente{i};
    std::vector<long long> parciales(nhilos, 0);
    std::vector<std::thread> hilos;

    for (int h = 0; h < nhilos; h++) {
        hilos.emplace_back([&, h]() {
            long long s = 0;
            size_t t;
            while ((t = siguiente++) < tareas.size())
                s += suma(tareas[t]);
            parciales[h] = s;
        });
    }
    for (auto& h : hilos) h.join();

    // 3. Juntar todo
    long long total = arriba;
    for (long long p : parciales) total += p;
    return total;
}

int main()
{
    const int N = (1 << 22) - 1;          // 22 niveles, unos 4 millones de nodos
    Node<int>* root = construir(1, N);

    std::cout << "Esperado: " << (long long)N * (N + 1) / 2 << "\n";
    std::cout << "Sin hilos: " << suma(root) << "\n";

    for (int nucleos = 4; nucleos <= 12; nucleos++) {
        auto t0 = std::chrono::steady_clock::now();
        long long total = ThreadingTreeSum(root, nucleos);   // 1 hilo por nucleo
        auto t1 = std::chrono::steady_clock::now();

        std::cout << nucleos << " hilos: " << total << "  ("
                  << std::chrono::duration<double, std::milli>(t1 - t0).count()
                  << " ms)\n";
    }

    destruir(root);
}
