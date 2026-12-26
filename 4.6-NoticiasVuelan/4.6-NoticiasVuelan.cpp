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

 Se busca saber el tamaño de la componente conexa para cada vértice.
 O(V+A) en tiempo porque cada vertice es visitado solo una vez y se hacen cosas constantes para cada uno.


 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

class ComponentesConexas {
private:
    vector<bool> visit;
    vector<int> comp; // comp[v] --> num comp a la que pertenece el vertice v
    vector<int> tamComp; // tamComp[i] --> tamaño de la componente i

    int dfs(Grafo const& g, int v) {
        visit[v] = true;
        int tam = 1;
        // Se puede usar el tamaño de tamComp para llevar el numero de componente a la que pertenece un vertice porque al principio este
        // valor es 0 y aumenta con cada componente nueva. 
        comp[v] = tamComp.size();

        for (int w : g.ady(v)) {
            if (!visit[w]) {
                tam += dfs(g, w);
            }
        }

        return tam;
    }


public:

    // O(V+A) en tiempo porque cada vertice es visitado solo una vez y se hacen cosas constantes para cada uno
    ComponentesConexas(Grafo const& g) : visit(g.V(), false), comp(g.V()) {

        for (auto v = 0; v < g.V(); ++v) {
            if (!visit[v]) { //Nueva componente conexa

                int tam = dfs(g, v);

                tamComp.push_back(tam);
            }
        }
    }

    int tamCompV(int v) {
        return tamComp[comp[v]];
    }
};


void resuelveCaso() {

    // leer los datos de la entrada
    int N, M; 
    cin >> N >> M;

    Grafo g(N); 

    int numUsu, v, w;
    for (int i = 0; i < M; ++i) {
        cin >> numUsu; //Tam grupo

        if (numUsu > 0) {
            cin >> v;

            for (int j = 1; j < numUsu; ++j) {
                cin >> w; //Se une un vertice con el siguiente

                g.ponArista(v - 1, w - 1);
                v = w;
            }

        }
    }

    // resolver el caso posiblemente llamando a otras funciones
    ComponentesConexas cc(g); //O(N + sumatorio(numUsu_i)). Es parecido a decir O(V+A) ya que sumatorio(numUsu_i) es proporcional a A

    cout << cc.tamCompV(0);
    for (int i = 1; i < N; ++i) {
        cout << ' ' << cc.tamCompV(i);
    }
    cout << '\n';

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
