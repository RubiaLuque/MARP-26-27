/*@ <authors>
 *
 * E86 Nombre Apellidos
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
using namespace std;

#include "Grafo.h"  // propios o los de las estructuras de datos de clase

/*@ <answer>

 Al tener que dividir a los amigos en dos grupos debemos ver si el grafo es bipartito. De esta forma no hay rivalidades (aristas) 
 entre los miembros de un mismo grupo (vertices), pero sí los grupos entre sí. 

 Si un grafo de rivalidades no es bipartito no se pueden hacer dos grupos.

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

class Rivalidades {
private:
    vector<bool> visit;
    vector<int> grupo; // grupo[i] = grupo al que pertenece el vertice i (0,1)

    bool bipartito;

    void bfs(Grafo const& g, int s) {
        queue<int> q;
        visit[s] = true;
        q.push(s);

        while (!q.empty() && bipartito) {
            int v = q.front(); q.pop();

            for (int w : g.ady(v)) {
                if (!visit[w]) {

                    // El grupo de w se decide en funcion del de v
                    grupo[v] == 0 ? grupo[w] = 1 : grupo[w] = 0;

                    visit[w] = true;
                    q.push(w);
                }
                // Si w ya habia sido visitado y tiene el mismo grupo que v es que el grafo no es bipartito
                else if (visit[w] && (grupo[v] == grupo[w])) {
                    bipartito = false;
                    break;
                }
            }
        }
    }

public:
    Rivalidades(Grafo const& g) : visit(g.V(), false), grupo(g.V()), bipartito(true) {
        for (int v = 0; v < g.V() && bipartito; ++v) {
            if (!visit[v]) {
                bfs(g, v);
            }
        }
    }

    bool Bipartito() const { return bipartito; }

};

void resuelveCaso() {

    // leer los datos de la entrada
    int A, R; 
    cin >> A >> R;

    Grafo g(A);

    int v, w;
    for (int i = 0; i < R; ++i) {
        cin >> v >> w;
        g.ponArista(v - 1, w - 1);
    }

    Rivalidades r(g);

    r.Bipartito() ? cout << "SI\n" : cout << "NO\n";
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
