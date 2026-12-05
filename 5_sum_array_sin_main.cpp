#include <iostream>
#include <thread>
#include <vector>

void SumaParcial(int* pv, int inicio, int fin, unsigned long* destino)
{
    unsigned long r = 0;
    for (int j = inicio; j < fin; j++)
        r += pv[j];
    *destino = r;
}

void ParesParcial(int* pv, int inicio, int fin, unsigned long* destino)
{
    unsigned long r = 0;
    for (int j = inicio; j < fin; j++)
        if (pv[j] % 2 == 0)
            r++;
    *destino = r;
}

//ths[i] = std::thread(ParesParcial, pv, inicio, fin, &sums[i]);

void ThreadingSum(int* pv, int sizev, unsigned long* sums, int sizes)
{
    std::vector<std::thread> ths(sizes);
    int largo = sizev / sizes;

    for (int i = 0; i < sizes; i++)
    {
        int inicio = i * largo;
        int fin = (i == sizes - 1) ? sizev : inicio + largo;
        ths[i] = std::thread(SumaParcial, pv, inicio, fin, &sums[i]);
    }

    for (int i = 0; i < sizes; i++)
        ths[i].join();
}

int main()
{
    unsigned long sums[5] = {0,0,0,0,0};
    int v[1000] = {11,58,12,98,68,55,98,65,16,44,14,22,31,9,66,25,7,69,66,45,88,14,99,94,2,91,2,10,64,17,80,22,22,97,92,49,4,39,41,16,98,67,72,94,49,93,56,78,74};
    ThreadingSum(v, 1000, sums, 5);
    for (auto i : sums)
        std::cout << i << "\n";
}
