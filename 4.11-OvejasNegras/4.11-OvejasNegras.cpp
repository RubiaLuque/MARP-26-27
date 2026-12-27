/*@ <authors>
 *
 * MARP64 Muxu Rubia
 *
 *@ </authors> */

#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

/*@ <answer>

 Si consideramos los espacios blancos como una componente conexa cada uno, saber cuántas ovejas blancas hay se obtiene de saber cuántos de estos
 espacios blancos existen, sin contar el fondo de la imagen. Si hay una única componente conexa es que no hay ovejas blancas.

 Por tanto, se crean tantas componentes conexas como espacios blancos formados por '.' unidos ortogonalmente haya. 

 Hacer un recorrido BFS o DFS nos dice cuántas componentes conexas distintas hay.

 La complejidad en tiempo es O(F*C) ya que tenemos F*C vértices y 4*F*C aristas, ya que cada vértice puede tener hasta 4 adyacentes.
 Quedaría O(F*C + 4*F*C) que se simplifica como O(F*C)

 @ </answer> */


 // ================================================================
 // Escribe el código completo de tu solución aquí debajo
 // ================================================================
 //@ <answer>

class OvejasNegras {
private:
    int F, C;
    int numOvejasBlancas;
    vector<vector<bool>> visit; // visit[i][j] = nodo i,j visitado o no

    const vector<pair<int, int>> dirs = { { 0, -1 },{ -1, 0 },{ 0, 1 },{ 1, 0 } }; //direcciones ortogonales

    void dfs(vector<string> const& bitmap, int i, int j) {
        visit[i][j] = true;

        for (auto d : dirs) {
            int dir_i = d.first + i;
            int dir_j = d.second + j;

            // Debe cumplirse que es un adyacente valido teniendo en cuenta que no se sale del bitmap, es una zona blanca y no ha sido visitado
            if (dirCorrecta(dir_i, dir_j) && bitmap[dir_i][dir_j] == '.' && !visit[dir_i][dir_j]) {
                dfs(bitmap, dir_i, dir_j);
            }
        }
    }

    bool dirCorrecta(int i, int j) const {
        if (i < 0 || i >= F || j < 0 || j >= C) return false;
        else return true;
    }

public:
    //O(F*C)
    OvejasNegras(vector<string> const& bitmap) : F(bitmap.size()), C(bitmap[0].size()), numOvejasBlancas(-1), visit(F, vector<bool>(C, false)) {
        // Se recorre el bitmap por filas y columnas haciendo dfs de cada componente conexa de espacios blancos
        for (int i = 0; i < F; ++i) {
            for (int j = 0; j < C; ++j) {
                if (bitmap[i][j] == '.' && !visit[i][j]) {
                    // Se ha encontrado una nueva componente conexa. Se inicializa a -1 para que no tenga en cuenta el fondo, ya que todas las 
                    // esquinas bordes son fondo blanco. La primera vez que se ejecute esto será porque está recorriendo el fondo
                    numOvejasBlancas++;
                    dfs(bitmap, i, j);

                }
            }
        }
    }

    int getNumOvejasBlancas() const {
        return numOvejasBlancas;
    }
};


void resuelveCaso() {

    // leer los datos de la entrada
    int C, F;
    cin >> C >> F;

    vector<string> bitmap(F);

    for (auto& l : bitmap) {
        cin >> l;
    }

    // resolver el caso posiblemente llamando a otras funciones
    OvejasNegras ovj(bitmap); //O(F*C)
    
    // escribir la solución
    cout << ovj.getNumOvejasBlancas() << '\n';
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
