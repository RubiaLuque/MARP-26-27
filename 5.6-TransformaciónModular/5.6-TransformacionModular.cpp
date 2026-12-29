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

//#include "..."  // propios o los de las estructuras de datos de clase

/*@ <answer>

Grafo implicito que se crea a la vez que se recorre. Los vértices son cada uno de los números en el rango 0..M-1. Las aristas son cada una
de las N operaciones que conectan un vertice x con el resultante de hacer (ai*x + bi) % M. 

Cada arista es una jugada. Se usa BFS para determinar el menor camino de S a T. El coste en tiempo es de O(V+A) donde:
    - Vertices (V): M
    - Aristas (A): M*N porque cada vertice tiene N aristas posibles
De esta forma el coste en tiempo queda como O(M + N*M)
 

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

class TransformacionModular {
private:
    vector<bool> visit;
    vector<int> dist;
    int minPasos;

    int bfs(int M, int S, int T, vector<pair<int, int>> const& sec) {
        
        if (S == T) return 0;

        queue<int> q;
        visit[S] = true;
        dist[S] = 0;

        q.push(S);

        while (!q.empty()) {
            int v = q.front(); q.pop();

            for (int i = 0; i < sec.size(); ++i) {
                int w = (sec[i].first * v + sec[i].second) % M;
                if (!visit[w]) {
                    dist[w] = dist[v] + 1;
                    visit[w] = true;

                    // La primera vez que se alcanza T es porque se ha encontrado la distancia minima
                    if (w == T) {
                        return dist[w];
                    }

                    q.push(w);
                }
            }
        }

        return -1; // Se se acaba BFS sin salir por haber encontrado T es que no es alcanzable
        
    }

public:
    TransformacionModular(int M, int S, int T, vector<pair<int,int>> const& sec) : visit(M, false), dist(M) {

        minPasos = bfs(M, S, T, sec);

    }

    int MinPasos() const { return minPasos; }

};

void resuelveCaso() {

    // leer los datos de la entrada
    int M, S, T; // modulo, num origen, num destino
    cin >> M >> S >> T;

    int N; // num operaciones disponibles
    cin >> N;

    vector<pair<int, int>> sec(N);

    for (int i = 0; i < N; ++i) {
        cin >> sec[i].first >> sec[i].second;
    }

    TransformacionModular tm(M, S, T, sec);

    cout << tm.MinPasos() << '\n';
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
