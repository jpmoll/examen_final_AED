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
