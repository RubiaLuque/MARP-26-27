/*@ <authors>
 *
 * MARP64 Muxu Rubia
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

#include "Grafo.h"  // propios o los de las estructuras de datos de clase

/*@ <answer>

 Coste en tiempo O(A + V) siendo A el numero de aritas y V de vértices de un grafo G. Se ha usado un espacio adicional O(V) para guardar
 para cada vértice a qué set pertenece.

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

class Bipartito {
private:
    vector<bool> visit;
    vector<int> sets; //Para cada vertice puede contener 0 o 1 indicando el set al que pertenece
    bool _esBipartito;

    void dfs(Grafo const& g, int v) {
        visit[v] = true;
        for (int w : g.ady(v)) {
            //Si un vertice no esta visitado se le añade al set contrario al actual
            if (!visit[w]) {
                sets[w] = sets[v] == 0 ? 1 : 0;
                dfs(g, w);
            }
            // Si un adyacente ya estaba visitado se comprueba si pertenece al mismo set que v
            else {
                if (sets[w] == sets[v]) { 
                    _esBipartito = false; 
                    break;
                }
            }
        }
    }

public:

    Bipartito(Grafo const& g) : visit(g.V()), sets(g.V()), _esBipartito(true) {
        for (int v = 0; v < g.V(); ++v) {
            if (!visit[v]) { //Nueva componente conexa
                sets[v] = 0; //El set del primer vertice de la nueva componente conexa es 0 por defecto
                dfs(g, v);
            }
        }
    }

    bool esBipartito() const { return _esBipartito; }

};


void resuelveCaso() {

    // leer los datos de la entrada
    int V, A;
    cin >> V >> A;

    Grafo g(V);

    int v, w;
    for (int i = 0; i < A; ++i) {
        cin >> v >> w;
        g.ponArista(v, w);
    }

    // resolver el caso posiblemente llamando a otras funciones
    Bipartito bp(g); 

    // escribir la solución
    bp.esBipartito() ? cout << "SI\n" : cout << "NO\n";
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
