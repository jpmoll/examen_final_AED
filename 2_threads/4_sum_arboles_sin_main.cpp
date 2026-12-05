#include <iostream>
#include <vector>
#include <thread>

using namespace std;

struct Nodo
{
    unsigned long dato;
    Nodo* izq;
    Nodo* der;

    Nodo(unsigned long valor)
    {
        dato = valor;
        izq = nullptr;
        der = nullptr;
    }
};

// Suma secuencial de todo un subárbol (lo que hace cada hilo)
unsigned long SumaSubarbol(Nodo* n)
{
    if (!n) return 0;
    return n->dato + SumaSubarbol(n->izq) + SumaSubarbol(n->der);
}

// Función del hilo: calcula y guarda en su casilla
void SumaParcial(Nodo* n, unsigned long* destino)
{
    *destino = SumaSubarbol(n);
}

// Baja 'nivel' niveles; al llegar a 0 lanza un hilo. Los nodos de arriba se suman aquí.
void Bajar(Nodo* n, int nivel, vector<thread>& ths, unsigned long* sums,
           int& usados, unsigned long& pendiente)
{
    if (!n) return;
    if (nivel == 0)
    {
        int pos = usados++;
        ths[pos] = thread(SumaParcial, n, &sums[pos]);
        return;
    }
    pendiente += n->dato;                       // nodo de arriba: lo suma el hilo principal
    Bajar(n->izq, nivel - 1, ths, sums, usados, pendiente);
    Bajar(n->der, nivel - 1, ths, sums, usados, pendiente);
}

// sums debe tener 2^nivel casillas. Devuelve el total (hilos + pendientes).
unsigned long ThreadingSumArbol(Nodo* raiz, int nivel, unsigned long* sums)
{
    int sizes = 1 << nivel;
    vector<thread> ths(sizes);
    int usados = 0;
    unsigned long total = 0;

    Bajar(raiz, nivel, ths, sums, usados, total);

    for (int i = 0; i < usados; i++)
        ths[i].join();

    for (int i = 0; i < usados; i++)
        total += sums[i];
    return total;
}

int main()
{
    // Construcción del árbol
    Nodo* raiz = new Nodo(10);

    raiz->izq = new Nodo(5);
    raiz->der = new Nodo(15);

    raiz->izq->izq = new Nodo(3);
    raiz->izq->der = new Nodo(7);

    raiz->der->izq = new Nodo(12);
    raiz->der->der = new Nodo(20);

    // Nivel a partir del cual se crearán los hilos
    int nivel = 2;

    // Espacio para almacenar las sumas parciales
    unsigned long sums[1 << nivel] = {};

    // Ejecutar suma paralela
    unsigned long resultado = ThreadingSumArbol(raiz, nivel, sums);

    cout << "Suma total del arbol: " << resultado << endl;

    // Mostrar resultados parciales
    cout << "\nSumas parciales de los hilos:" << endl;
    for (int i = 0; i < (1 << nivel); i++)
    {
        cout << "Hilo " << i << ": " << sums[i] << endl;
    }

    // Liberar memoria
    // (Eliminación recursiva)
    return 0;
}
