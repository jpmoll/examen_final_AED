#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <thread>
#include <vector>

// Todas ordenan el rango [ini, fin): ini se incluye, fin no

// ===================== QUICKSORT =====================
void quicksort(int* v, int ini, int fin)
{
    if (fin - ini <= 1) return;
    int pivote = v[ini + (fin - ini) / 2];
    int i = ini, j = fin - 1;
    while (i <= j) {
        while (v[i] < pivote) i++;
        while (v[j] > pivote) j--;
        if (i <= j) std::swap(v[i++], v[j--]);
    }
    quicksort(v, ini, j + 1);
    quicksort(v, i, fin);
}

// ===================== MERGESORT =====================
// Junta dos mitades ya ordenadas: [ini, mid) y [mid, fin)
void mezclar(int* v, int ini, int mid, int fin)
{
    std::vector<int> tmp;
    int i = ini, j = mid;
    while (i < mid && j < fin)
        tmp.push_back(v[j] < v[i] ? v[j++] : v[i++]);
    while (i < mid) tmp.push_back(v[i++]);
    while (j < fin) tmp.push_back(v[j++]);
    std::copy(tmp.begin(), tmp.end(), v + ini);
}

void mergesort(int* v, int ini, int fin)
{
    if (fin - ini <= 1) return;
    int mid = ini + (fin - ini) / 2;
    mergesort(v, ini, mid);
    mergesort(v, mid, fin);
    mezclar(v, ini, mid, fin);
}

// ===================== FUNCTORES =====================
struct Quick { void operator()(int* v, int ini, int fin) const { quicksort(v, ini, fin); } };
struct Merge { void operator()(int* v, int ini, int fin) const { mergesort(v, ini, fin); } };
struct Std   { void operator()(int* v, int ini, int fin) const { std::sort(v + ini, v + fin); } };

// ===================== THREADS =====================
template <typename Sort>
void threading_sort(int* v, int sizev, int nhilos, Sort ordenar)
{
    // limites[i] es donde empieza el trozo i
    std::vector<int> limites;
    for (int i = 0; i <= nhilos; i++)
        limites.push_back((long long)sizev * i / nhilos);

    // 1. Cada hilo ordena su trozo
    std::vector<std::thread> hilos;
    for (int i = 0; i < nhilos; i++)
        hilos.emplace_back(ordenar, v, limites[i], limites[i + 1]);
    for (auto& h : hilos) h.join();

    // 2. Mezclar los trozos de dos en dos, tambien con hilos
    for (int paso = 1; paso < nhilos; paso *= 2) {
        hilos.clear();
        for (int i = 0; i + paso < nhilos; i += 2 * paso) {
            int fin = std::min(i + 2 * paso, nhilos);
            hilos.emplace_back(mezclar, v, limites[i], limites[i + paso], limites[fin]);
        }
        for (auto& h : hilos) h.join();
    }
}

// ===================== LAS 3 FUNCIONES =====================
int num_hilos()
{
    unsigned n = std::thread::hardware_concurrency();   // nucleos de la PC
    return n == 0 ? 4 : n;                              // 0 = no se pudo saber
}

void ThreadingQuickSort(int* v, int sizev) { threading_sort(v, sizev, num_hilos(), Quick()); }
void ThreadingMergeSort(int* v, int sizev) { threading_sort(v, sizev, num_hilos(), Merge()); }
void ThreadingStdSort(int* v, int sizev)   { threading_sort(v, sizev, num_hilos(), Std()); }

// ===================== PRUEBA =====================
void probar(const char* nombre, void (*f)(int*, int), std::vector<int> v)  // v es una copia
{
    f(v.data(), v.size());
    std::cout << nombre << ": "
              << (std::is_sorted(v.begin(), v.end()) ? "ordenado" : "ERROR")
              << " | primeros: ";
    for (int i = 0; i < 5; i++) std::cout << v[i] << " ";
    std::cout << "\n";
}

int main()
{
    // Arreglo grande para que se note el uso de los nucleos
    std::vector<int> v(10000000);
    for (auto& x : v) x = std::rand() % 1000000;

    std::cout << "Hilos usados: " << num_hilos() << "\n";
    probar("QuickSort", ThreadingQuickSort, v);
    probar("MergeSort", ThreadingMergeSort, v);
    probar("std::sort", ThreadingStdSort, v);
}
