/*@ <authors>
 *
 * MARP64 Muxu Rubia
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <deque>
using namespace std;

#include "Digrafo.h"  // propios o los de las estructuras de datos de clase

/*@ <answer>

 Problema de ordenación topológica: hacer postorden inverso si el grafo no tiene ciclos.
 Coste en tiempo O(V+A) de hacer dfs.

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

class Tareas {
private:
    vector<bool> visit;
    deque<int> orden; // Orden topologico
    vector<bool> apilado; // apilado[v] = ¿esta el vertice v apilado?

    bool hayCiclo;

    void dfs(Digrafo const& g, int v) {
        visit[v] = true;
        apilado[v] = true;

        for (int w : g.ady(v)) {
            if (hayCiclo) return;

            if (!visit[w])
                dfs(g, w);

            // Si no esta visitado no puede estar apilado. Asi que si esta visitado mirara esta condicion
            else if (apilado[w]) { 
                hayCiclo = true;
            }
        }

        apilado[v] = false;
        orden.push_front(v); // Se añade al orden topologico
    }

public:
    //O(V+A)
    Tareas(Digrafo const& g) : visit(g.V(), false), apilado(g.V(), false), hayCiclo(false) {
        for (int v = 0; v < g.V(); ++v) {
            if (!visit[v]) {
                dfs(g, v);
            }
        }
    }

    bool HayCiclo() const { return hayCiclo; }

    deque<int> const& OrdenTopologico() const { return orden; }

};

void resuelveCaso() {

    // leer los datos de la entrada
    int N, M;
    cin >> N >> M;

    Digrafo g(N);

    int v, w;
    for (int i = 0; i < M; ++i) {
        cin >> v >> w;
        g.ponArista(v - 1, w - 1);
    }

    Tareas t(g);

    if (t.HayCiclo()) cout << "IMPOSIBLE\n";
    else {
        auto orden = t.OrdenTopologico();

        cout << orden.front() + 1; orden.pop_front();

        for (int i = 1; i < g.V(); ++i) {
            cout << " " << orden.front() + 1; 
            orden.pop_front();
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
