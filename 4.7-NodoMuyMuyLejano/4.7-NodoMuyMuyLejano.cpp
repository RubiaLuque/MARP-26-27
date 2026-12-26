/*@ <authors>
 *
 * MARP64 Muxu Rubia
 * 
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
using namespace std;

#include "Grafo.h"  // propios o los de las estructuras de datos de clase

/*@ <answer>


 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

class TTL {
private:
    vector<bool> visit;
    vector<int> dist;

    //O(V+A)
    void bfs(Grafo const& g, int v, int ttl) {
        queue<int> q;
        dist[v] = 0;
        visit[v] = true;

        q.push(v);

        while (!q.empty()) {
            int x = q.front(); q.pop();
            for (int w : g.ady(x)) {
                if (!visit[w] && dist[x] + 1 <= ttl) {
                    dist[w] = dist[x] + 1;
                    visit[w] = true;
                    q.push(w);
                }
            }
        }
    }

public:
    TTL(Grafo const& g, int s, int ttl) : visit(g.V(), false), dist(g.V()) {
        bfs(g, s, ttl); //O(V+A)
    }

    //O(V)
    int noAlcanzables() {
        int numLejanos = 0;

        for (int i = 0; i < visit.size(); ++i) {
            visit[i] == false ? numLejanos++ : 0 ;
        }

        return numLejanos;
    }

};

void resuelveCaso() {

    int N, C; // num nodos, num conexiones
    cin >> N >> C;

    Grafo g(N);

    int v, w;
    for (int i = 0; i < C; ++i) {
        cin >> v >> w;
        g.ponArista(v - 1, w - 1);
    }

    int K;
    cin >> K;
    int s, ttl;
    //O(K*(N+C))
    for (int i = 0; i < K; ++i) {
        cin >> s >> ttl;

        TTL t(g, s-1, ttl);
        cout << t.noAlcanzables() << '\n';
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
