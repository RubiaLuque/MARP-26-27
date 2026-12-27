/*@ <authors>
 *
 * E86 Nombre Apellidos
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

#include "Digrafo.h"  // propios o los de las estructuras de datos de clase

/*@ <answer>

 

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

class Restaurantes {
private:
    vector<bool> visit;
    vector<bool> visitInv;
    int V;

    //O(V + A)
    void dfs(Digrafo const& g, int v) {
        visit[v] = true;

        for (int w : g.ady(v)) {
            if(!visit[w]) dfs(g, w);
        }
    }

    //O(V + A)
    void dfsInv(Digrafo const& gInv, int v) {
        visitInv[v] = true;

        for (int w : gInv.ady(v)) {
            if(!visitInv[w]) dfsInv(gInv, w);
        }
    }


public:
    //O(V + A)
    Restaurantes(Digrafo const& g, Digrafo const& gInv, int orig, int dest) : visit(g.V(), false), visitInv(g.V(), false), V(g.V()) {
        
        dfs(g, orig); // Con esto se recorren todos los nodos accesibles desde origen
        dfsInv(gInv, dest); // Todos los nodos accesibles desde destino en el grafo inverso ya que debe comprobarse que puede volver desde un nodo al camino hacia destino
    }

    // Alcanzable desde origen en grafo original
    bool alcanzable(int v) const { return visit[v]; }

    // La interseccion de los nodos visitados en grafo inverso y grafo normal es el numero de restaurantes que deben servir paella
    int numRestaurantes() const {
        int rest = 0;
        for (int i = 0; i < V; ++i) {
            if (visit[i] && visitInv[i]) rest++;
        }

        return rest - 2; // Se restan los restaurantes de origen y destino
    }
};

void resuelveCaso() {

    // leer los datos de la entrada
    int V, A;
    cin >> V >> A;

    Digrafo g(V);

    int v, w;
    for (int i = 0; i < A; ++i) {
        cin >> v >> w;
        g.ponArista(v - 1, w - 1);
    }

    Digrafo gInv = g.inverso();

    int Q;
    cin >> Q;

    int orig, dest;
    // O(Q*(N+A))
    for (int i = 0; i < Q; ++i) {
        cin >> orig >> dest;
        Restaurantes r(g, gInv, orig -1, dest -1); //O(N + A)
        if (r.alcanzable(dest - 1)) {
            cout << r.numRestaurantes();
        }
        else cout << "IMPOSIBLE";
        cout << '\n';
    }
    cout << "---\n";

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
