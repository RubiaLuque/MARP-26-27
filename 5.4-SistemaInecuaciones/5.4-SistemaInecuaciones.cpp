/*@ <authors>
 *
 * E86 Nombre Apellidos
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <deque>
using namespace std;

#include "Digrafo.h"  // propios o los de las estructuras de datos de clase

/*@ <answer>

 Problema de ordenacion topologica. Si tiene ciclos no es posible.
 Si sí es posible se generan las aristas de forma que xi < xj sea xi --> xj. De esta forma el primero en la cola es el menor de todos.
 Se le asigna el menor valor, por ejemplo 0, y se aumenta el valor en 1 a medida que se avanza en la cola. 

 Coste en tiempo O(V+A) por hacer dfs

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

class Inecuaciones {
private:
    vector<bool> visit;
    vector<bool> apilado;
    deque<int> orden;
    vector<int> valor; // valor[i] = valor que debe tomar el vertice i para satisfacer las inecuaciones 
    bool hayCiclo;

    void dfs(Digrafo const& g, int v) {
        visit[v] = true;
        apilado[v] = true;

        for (int w : g.ady(v)) {
            if (hayCiclo) return;

            if (!visit[w]) dfs(g, w);

            else if (apilado[w]) hayCiclo = true;
        }

        apilado[v] = false;
        orden.push_front(v);
    }

public:
    Inecuaciones(Digrafo const& g) : visit(g.V(), false), apilado(g.V(), false), valor(g.V()), hayCiclo(false) {
        for (int v = 0; v < g.V(); ++v) {
            if(!visit[v])
                dfs(g, v);
        }
    }

    bool HayCiclo() const { return hayCiclo; }

    vector<int> const& valoresXi() {
        
        for (int i = 0; i < valor.size(); ++i) {
            int xi = orden.front(); orden.pop_front();
            valor[xi] = i;
        }

        return valor;
    }
};

void resuelveCaso() {

    // leer los datos de la entrada
    int N, M;
    cin >> N >> M; //num variables, num inecuaciones

    Digrafo g(N);

    int v, w;
    for (int i = 0; i < M; ++i) {
        cin >> v >> w;
        g.ponArista(v - 1, w - 1);
    }

    Inecuaciones inec(g);

    if (inec.HayCiclo()) cout << "NO\n";
    else {
        cout << "SI ";
        vector<int> const& val = inec.valoresXi();
        for (int i = 0; i < N; ++i) {
            cout << val[i] << ' ';
        }
        cout << '\n';
    }

}

//@ </answer>
//  Lo que se escriba debajo de esta línea ya no forma parte de la solución.

int main() {
    // entrada/salida rápida
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // ajustes para que cin extraiga directamente de un fichero (solamente en local)
#ifndef DOMJUDGE
    ifstream in("casos.txt");
    if (!in.is_open()) {
        cout << "Error: no se ha podido abrir el archivo de entrada." << endl;
        // sin fichero no hay nada que leer, y cin >> ... dejaría las
        // variables sin tocar, con su valor basura
        return 1;
    }
    auto cinbuf = cin.rdbuf(in.rdbuf());
#endif

    int numCasos;
    cin >> numCasos;
    for (int i = 0; i < numCasos; ++i)
        resuelveCaso();

    // para dejar todo como estaba al principio
#ifndef DOMJUDGE
    cin.rdbuf(cinbuf);
#endif
    return 0;
}
