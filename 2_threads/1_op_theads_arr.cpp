#include <iostream>
#include <vector>
#include <thread>

struct Suma {
    unsigned long inicial() const { return 0; }
    unsigned long operator()(unsigned long r, unsigned long x) const { return r + x; }
};

struct Maximo {
    unsigned long inicial() const { return 0; }   // v no tiene negativos
    unsigned long operator()(unsigned long r, unsigned long x) const { return r > x ? r : x; }
};

struct ContarPares {
    unsigned long inicial() const { return 0; }
    unsigned long operator()(unsigned long r, unsigned long x) const { return r + (x % 2 == 0 ? 1 : 0); }
};

template <typename Op>
void threading_op(const int* pv, int sizev, unsigned long* res, int sizes, Op op)
{
    std::vector<std::thread> hilos;
    int base  = sizev / sizes;   // elementos por trozo
    int resto = sizev % sizes;   // los primeros 'resto' trozos llevan 1 elemento extra
    int inicio = 0;

    for (int i = 0; i < sizes; i++) {
        int largo = base + (i < resto ? 1 : 0);

        hilos.emplace_back([=]() {
            unsigned long r = op.inicial();
            for (int j = inicio; j < inicio + largo; j++)
                r = op(r, pv[j]);
            res[i] = r;          // cada hilo escribe en su propia casilla
        });

        inicio += largo;
    }

    for (auto& h : hilos) h.join();
}

int main()
{
    unsigned long sums[5] = {0,0,0,0,0};
    int v[1000] = {11,58,12,98,68,55,97,98,64,17,86,13,7,73,6,82,89,74};

    threading_op(v, 1000, sums, 5, Suma());
    std::cout<<"Suma:\n";
    for (auto i : sums)
        std::cout<<i<<"\n";

    threading_op(v, 1000, sums, 5, Maximo());
    std::cout<<"Maximo:\n";
    for (auto i : sums)
        std::cout<<i<<"\n";

    threading_op(v, 1000, sums, 5, ContarPares());
    std::cout<<"Pares:\n";
    for (auto i : sums)
        std::cout<<i<<"\n";
}
