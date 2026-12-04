#include <iostream>
#include <vector>
using namespace std;

template <typename T>
struct Min {
    bool operator()(const T& a, const T& b) const { return a < b; }
};

template <typename T>
struct Max {
    bool operator()(const T& a, const T& b) const { return a > b; }
};

template <typename T, typename Comp = Min<T>>
class ArrayHeap {
    vector<T> a;   // a[0] es la raiz
    size_t d;   // cantidad de hijos por nodo
    Comp comp;

    size_t parent(size_t i) const { return (i - 1) / d; }
    // c va de 0 a d-1
    size_t child(size_t i, size_t c) const { return d * i + c + 1; }

public:
    ArrayHeap(size_t hijos = 2) : d(hijos) {}

    bool empty() const { return a.empty(); }
    size_t size() const { return a.size(); }

    // Precondicion: el heap no esta vacio
    const T& top() const { return a[0]; }

    void push(const T& x) {
        // 1. Poner al final
        a.push_back(x);

        // 2. Subir mientras sea mejor que su padre
        size_t i = a.size() - 1;
        while (i > 0 && comp(a[i], a[parent(i)])) {
            swap(a[i], a[parent(i)]);
            i = parent(i);
        }
    }

    bool pop() {
        if (empty()) return false;

        // 1. El ultimo pasa a la raiz
        a[0] = a.back();
        a.pop_back();

        // 2. Bajar: se cambia con el mejor de sus hijos
        size_t i = 0;
        while (true) {
            size_t best = i;
            for (size_t c = 0; c < d; c++) {
                size_t k = child(i, c);
                if (k < a.size() && comp(a[k], a[best])) best = k;
            }
            if (best == i) break;
            swap(a[i], a[best]);
            i = best;
        }
        return true;
    }

    void print() const {
        size_t level = 1, count = 0;
        for (size_t i = 0; i < a.size(); i++) {
            cout << a[i] << " ";
            if (++count == level) { cout << "| "; level *= d; count = 0; }
        }
        cout << endl;
    }
};

int main() {
    const int H = 2;  // cambia a 3 para un heap de 3 hijos

    int datos[] = {55, 42, 61, 11, 44, 57, 68, 58};

    ArrayHeap<int, Min<int>> minH(H);
    ArrayHeap<int, Max<int>> maxH(H);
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
