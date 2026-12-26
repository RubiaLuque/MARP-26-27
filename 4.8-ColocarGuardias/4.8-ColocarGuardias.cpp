/*@ <authors>
 *
 * E86 Nombre Apellidos
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

#include "Grafo.h"  // propios o los de las estructuras de datos de clase

/*@ <answer>

 Hay que comprobar si el grafo es o no bipartito: 
  - Si lo es, se puede conseguir colocar guardias de forma que estén vigiladas todas las calles. Se puede modificar el grafico visualmente 
  de forma que queden dos grupos con aristas que vayan de uno a otro pero no entre los vértices de cada grupo. 
  - Si no lo es, es imposible colocar los guardias.

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

class Guardias {
private:
    vector<bool> visit;
    vector<bool> tieneGuardia;

    bool bipartito;
    int numGuardias;
    pair<int, int> grupos; //Num vertices en cada grupo (con y sin guardias)

    void bfs(Grafo const& g, int s) {
        queue<int> q;
        visit[s] = true;
        tieneGuardia[s] = true; //El origen empieza con un guardia
        grupos.first++;
        q.push(s);

        while (!q.empty() && bipartito) {
            int v = q.front(); 
            q.pop();

            for (int w : g.ady(v)) {
                if (!visit[w]) {
                    visit[w] = true;
                    tieneGuardia[w] = !tieneGuardia[v]; // w tiene o no guardia en funcion de si v lo tenia
                    tieneGuardia[w] ? grupos.first++ : grupos.second++;

                    q.push(w);
                }
                //Si encontramos un vertice ya visitado que une dos vértices del mismo grupo (con o sin guardia) el grafo no es bipartito y no se puede
                if (visit[w] && (tieneGuardia[v] == tieneGuardia[w])) {
                    bipartito = false;
                    break;
                }
            }

        }
    }

public:

    //O(V + A)
    Guardias(Grafo const& g) : visit(g.V(), false), tieneGuardia(g.V(), false), bipartito(true), numGuardias(0) {
        for (int v = 0; v < g.V() && bipartito; ++v) {
            if (!visit[v]) { //Nueva componente conexa

                // Se trata cada componente de forma independiente en lo referente a integrantes de un grupo u otro
                grupos = { 0,0 }; 

                bfs(g, v);

                // Como se puede dividir en dos grupos, cualquiera de ellos puede ser el que tenga los guardias asi que nos quedamos con 
                // el menor grupo
                numGuardias += min(grupos.first, grupos.second);
            }
        }
    }

    int NumGuardias() const { return numGuardias; }

    bool EsPosible() const { return bipartito; }

};


void resuelveCaso() {

    // leer los datos de la entrada
    int N, C; 
    cin >> N >> C;

    Grafo g(N);

    int v, w;
    for (int i = 0; i < C; ++i) {
        cin >> v >> w;
        g.ponArista(v - 1, w - 1);
    }

    Guardias guardias(g);

    guardias.EsPosible() ? cout << guardias.NumGuardias() : cout << "IMPOSIBLE";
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
