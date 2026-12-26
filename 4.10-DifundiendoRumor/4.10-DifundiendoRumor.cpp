/*@ <authors>
 *
 * E86 Nombre Apellidos
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <cstdint>
using namespace std;

#include "Grafo.h"  // propios o los de las estructuras de datos de clase

/*@ <answer>

 Se trata de buscar el personaje que menos pide en cada grupo de amigos. Esto es encontrar el menor valor en cada componente conexa y sumarlos

 Se puede hacer cualquier tipo de recorrido DFS o BFS en coste en tiempo O(V + A).

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

class Rumor {
private:
    vector<bool> visit;
    int oroMin;
    int totalMin;

    void bfs(Grafo const& g, int s, vector<int> const& oro) {
        queue<int> q;
        visit[s] = true;
        oroMin = oro[s];
        q.push(s);

        while (!q.empty()) {
            int v = q.front(); q.pop();
            //if (oroMin > oro[v]) oroMin = oro[v];

            for (int w : g.ady(v)) {
                if (!visit[w]) {
                    if (oroMin > oro[w]) oroMin = oro[w];

                    visit[w] = true;
                    q.push(w);
                }
            }
        }
    }

public:
    //O(V+A)
    Rumor(Grafo const& g, vector<int> const& oro) : visit(g.V(), false), oroMin(INT32_MAX), totalMin(0) {
        for (int v = 0; v < g.V(); ++v) {
            if (!visit[v]) {
                bfs(g, v, oro);

                totalMin += oroMin;
            }
        }
    }

    int MinOro() const { return totalMin; }

};

void resuelveCaso() {

    int N, C;
    cin >> N >> C;

    vector<int> oro(N);
    for (int i = 0; i < N; ++i) {
        cin >> oro[i];
    }

    Grafo g(N);
    int v, w;
    for (int i = 0; i < C; ++i) {
        cin >> v >> w;
        g.ponArista(v - 1, w - 1);
    }

    Rumor r(g, oro); //O(N + C)
    cout << r.MinOro() << '\n';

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
