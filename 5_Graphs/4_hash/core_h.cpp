#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
using namespace std;

// =====================================================================================
//  ===================  INICIO DEL CORE (esto es lo que se memoriza)  =================
// =====================================================================================

// S: estructura que guarda las colisiones de UN casillero (lista simplemente enlazada)
template <typename T>
class CList {
    struct Node {
        T v; Node* next;
        Node(const T& x) : v(x), next(nullptr) {}
    };
    Node* head;
    int n;

    bool find(const T& x, Node**& pp) {          // pp = dirección del puntero que apunta al nodo
        pp = &head;
        while (*pp && !((*pp)->v == x)) pp = &((*pp)->next);
        return *pp != nullptr;
    }
public:
    CList() : head(nullptr), n(0) {}
    ~CList() { while (head) { Node* t = head; head = head->next; delete t; } }
    CList(const CList&) = delete;
    CList& operator=(const CList&) = delete;

    int size() const { return n; }               // (solo se usa para medir colisiones)
    bool find(const T& x) { Node** pp; return find(x, pp); }
    bool insert(const T& x) {
        Node** pp;
        if (find(x, pp)) return false;           // ya estaba
        *pp = new Node(x); n++;                  // pp quedó en el next nulo del final
        return true;
    }
    bool remove(const T& x) {
        Node** pp;
        if (!find(x, pp)) return false;
        Node* t = *pp; *pp = t->next; delete t; n--;
        return true;
    }
};

// F: función de dispersión, polinomial base 31 (método de Horner)
struct HPoli31 {
    int operator()(const string& s, int m) const {
        int h = 0;
        for (char c : s) h = (h * 31 + (unsigned char)c) % m;   // % m en cada paso: no hay desborde
        return h;
    }
};

// La tabla: Z casilleros; cada operación calcula el índice y delega en el casillero
template <typename T, template <typename> class S, typename F, int Z>
class CHashTable {
    S<T> tabla[Z];
    F hash;
    int index(const T& k) const { return hash(k, Z); }
public:
    bool insert(const T& k) { return tabla[index(k)].insert(k); }
    bool find(const T& k)   { return tabla[index(k)].find(k); }
    bool remove(const T& k) { return tabla[index(k)].remove(k); }
    int slotSize(int i) const { return tabla[i].size(); }       // (solo para medir)
};

// =====================================================================================
//  ====================  FIN DEL CORE  ================================================
//  DESDE AQUÍ HASTA EL FINAL NO FORMA PARTE DEL CORE: solo son pruebas para comparar
//  funciones de dispersión (lo que pide el profesor), no hace falta memorizarlo.
// =====================================================================================

// Funciones extra solo para comparar contra HPoli31
struct HSuma {                                   // MALA: "ab" y "ba" dan lo mismo
    int operator()(const string& s, int m) const {
        int h = 0;
        for (char c : s) h = (h + (unsigned char)c) % m;
        return h;
    }
};
struct HDjb2 {                                   // buena: empieza en 5381 y multiplica por 33
    int operator()(const string& s, int m) const {
        int h = 5381 % m;
        for (char c : s) h = (h * 33 + (unsigned char)c) % m;
        return h;
    }
};

// Inserta todos los datos y cuenta: colisiones, casilleros vacíos y la lista más larga
template <typename F, int Z>
void contar(const char* nombre, const vector<string>& datos) {
    CHashTable<string, CList, F, Z> t;
    for (const string& s : datos) t.insert(s);
    int colisiones = 0, vacios = 0, maxLista = 0;
    for (int i = 0; i < Z; i++) {
        int c = t.slotSize(i);
        if (c == 0) vacios++;
        if (c > 1) colisiones += c - 1;          // cada elemento extra en un casillero es una colisión
        if (c > maxLista) maxLista = c;
    }
    cout << "  Z=" << setw(3) << Z << "  " << left << setw(8) << nombre << right
         << " colisiones=" << setw(3) << colisiones
         << "  vacios=" << setw(3) << vacios
         << "  maxLista=" << maxLista << "\n";
}

template <int Z>
void todas(const vector<string>& datos) {
    contar<HSuma,   Z>("Suma",   datos);
    contar<HPoli31, Z>("Poli31", datos);
    contar<HDjb2,   Z>("Djb2",   datos);
}

int main() {
    const char* ape[] = {"Andrade Rios", "Apaza Calizaya", "Baca Flores", "Barreros Rodriguez",
        "Benique Huaman", "Bravo Rivera", "Bustamante Mamani", "Cama Choque", "Camaña Champi",
        "Carrera Alfaro", "Conchacalla Quispe", "Concha Castro", "Cruz Ponce", "Failoc Castro",
        "Farfan Begazo", "Gonzales Begazo", "Huaman Amanqui", "Lajo Atayupanqui", "Loayza Paucar"};
    const char* nom[] = {"Jaime Gabriel", "Sergio Derzu", "Gabriel Alejandro", "Olga Angelica",
        "Ruth Mery", "Rodrigo Diogo Emanuel", "Gustavo Raul", "Edison Nicolas", "Fernando Jose",
        "Samir Fabrizio", "Miguel Angel", "Ana Cecilia", "Fernanda Raquel", "Ariana Camila",
        "Luciana Milagros", "Ivan Alexandrovich", "Victor Santiago", "Anibal", "Leonardo Andre"};
    const int N = 19;

    vector<string> reales, combos;               // reales: 19 nombres; combos: 19x19 = 361 nombres
    for (int i = 0; i < N; i++) {
        reales.push_back(string(ape[i]) + " " + nom[i]);
        for (int j = 0; j < N; j++) combos.push_back(string(ape[i]) + " " + nom[j]);
    }

    cout << "Nombres reales (" << reales.size() << ")\n";
    todas<67>(reales); todas<71>(reales); todas<79>(reales); todas<97>(reales); todas<101>(reales);

    cout << "\nCombinaciones apellido x nombre (" << combos.size() << ")  <- aquí se nota la diferencia\n";
    todas<67>(combos); todas<71>(combos); todas<79>(combos); todas<97>(combos); todas<101>(combos);

    CHashTable<string, CList, HPoli31, 67> t;    // uso básico de la tabla
    t.insert("Cruz Ponce Fernanda Raquel");
    cout << "\nfind(Cruz Ponce Fernanda Raquel) = " << boolalpha << t.find("Cruz Ponce Fernanda Raquel") << "\n";
    t.remove("Cruz Ponce Fernanda Raquel");
    cout << "tras remove                      = " << t.find("Cruz Ponce Fernanda Raquel") << "\n";
    return 0;
}
