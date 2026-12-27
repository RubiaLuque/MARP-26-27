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

//#include "Digrafo.h"  // propios o los de las estructuras de datos de clase

/*@ <answer>
 Grafo implícito que se genera a la vez que se recorre.
 Los adyacentes para cada numero son los numeros resultantes de las 3 posibles operaciones.
 Como el maximo de numeros alcanzables de la maquina es 10.000 (debido a que tiene 4 dígitos) y cada uno tiene 3 posibles aristas, 
 el coste en tiempo es constante y se podría expresar como O(10.000 + 3*10.000). Para un caso general en el que una máquina tiene D dígitos
 el coste está en O(10^D).


 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

class MaquinaCalculadora {
private:
    vector<bool> visit;
    vector<int> dist;
    int dest;

    void bfs(int orig, int dest) {
        queue<int> q;
        visit[orig] = true;
        dist[orig] = 0;
        q.push(orig);

        while (!q.empty()) {
            int num = q.front(); q.pop();

            if (num == dest) break;

            //Adyacentes a num
            for (int i = 0; i < 3; ++i) {
                int res = operaciones(i, num);

                if (!visit[res]) {
                    visit[res] = true;
                    dist[res] = dist[num] + 1;
                    q.push(res);
                }

                if (res == dest) break;
            }
        }

    }

    int operaciones(int caso, int num) {
        switch (caso) {
        case 0: //suma
            return (num + 1) % 10000;
            
        case 1: //multiplicacion
            return (num * 2) % 10000;

        case 2:
            return (num / 3) % 10000;

        }
    }

public:
    MaquinaCalculadora(int orig, int dest) : visit(10000, false), dist(10000), dest(dest) {
        bfs(orig, dest);
    }

    int MinPulsaciones() const { return dist[dest]; }
};

void resuelveCaso() {

    // leer los datos de la entrada
    int orig, dest;
    cin >> orig >> dest;

    MaquinaCalculadora mc(orig, dest);

    cout << mc.MinPulsaciones() << '\n';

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
