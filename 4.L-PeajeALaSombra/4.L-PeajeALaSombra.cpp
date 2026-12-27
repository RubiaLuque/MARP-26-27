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

 Partiendo de 3 puntos diferentes obtener el punto medio mas cercano a los 3, es decir, la intersección que menos calles sume de recorrido 
 total. Como queremos saber las distancias mas cortas se usa BFS.

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

class Peaje {
private:
    vector<bool> visit;
    vector<int> dist;

    void bfs(Grafo const& g, int s) { //O(V + A)
        queue<int> q;
        dist[s] = 0;
        visit[s] = true;
        q.push(s);

        while (!q.empty()) {
            int v = q.front(); q.pop();

            for (int w : g.ady(v)) {
                if (!visit[w]) {
                    visit[w] = true;
                    dist[w] = dist[v] + 1;
                    q.push(w);
                }
            }
        }
    }

public:
    //O(V + A)
    Peaje(Grafo const& g, int s) : visit(g.V(), false), dist(g.V()) {
        bfs(g, s);
    }

    int distancia(int v) const {
        return dist[v];
    }
};

void resuelveCaso() {

    // leer los datos de la entrada
    int N, C, Alex, Lucas, Trabajo; //num intersecciones, num calles, casa alex, casa lucas, trabajo
    cin >> N >> C >> Alex >> Lucas >> Trabajo;

    Grafo g(N);

    int v, w;
    for (int i = 0; i < C; ++i) {
        cin >> v >> w;
        g.ponArista(v-1, w-1);
    }
    
    // Se hace bfs partiendo de cada uno de los 3 orígenes y se comparan las distancias a cada vértice del grafo para quedarnos con la 
    // suma de ellas que sea menor.
    Peaje pAlex(g, Alex - 1); //O(N+C)
    Peaje pLucas(g, Lucas - 1); //O(N+C)
    Peaje pTrabajo(g, Trabajo - 1); //O(N+C)

    //O(N)
    int min = INT32_MAX;
    for (int v = 0; v < N; ++v) {
        int sum = pAlex.distancia(v) + pLucas.distancia(v) + pTrabajo.distancia(v);
        if (sum < min) min = sum;
    }

    cout << min << '\n';
    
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
