#include <iostream>
#include <vector>
#include <list>

using namespace std;

// Guardamos tanto el ID como las veces que aparece
struct Nodo {
    int id;
    int frecuencia;
};

class Tabla {
private:
    int TAM;
    vector<list<Nodo>> tabla;

    int fun(int id) {
        return id % TAM;
    }

public:
    // Inicializamos TAM correctamente usando : TAM(tam)
    Tabla(int tam) : TAM(tam) {
        tabla.resize(TAM);
    }

    void insertar(int id) {
        int idx = fun(id);

        // 1. Buscamos si el ID ya existe en esta lista (por si hubo colisiones)
        for (auto& nodo : tabla[idx]) {
            if (nodo.id == id) {
                nodo.frecuencia++; // Si ya existe, solo sumamos 1
                return;
            }
        }

        // 2. Si no existía, lo añadimos por primera vez con frecuencia 1
        tabla[idx].push_back({id, 1});
    }

    // Busca el ID con mayor frecuencia, lo borra de la tabla y lo devuelve
    int extraerMayor() {
        int maxFrec = -1;
        int idGanador = -1;
        int idxGanador = -1;

        // Recorremos todas las cubetas de la tabla
        for (int i = 0; i < TAM; i++) {
            for (auto& nodo : tabla[i]) {
                if (nodo.frecuencia > maxFrec) {
                    maxFrec = nodo.frecuencia;
                    idGanador = nodo.id;
                    idxGanador = i;
                }
            }
        }

        // borramos el ganador de su lista para no volver a elegirlo
        if (idxGanador != -1) {
            for (auto it = tabla[idxGanador].begin(); it != tabla[idxGanador].end(); ++it) {
                if (it->id == idGanador) {
                    tabla[idxGanador].erase(it);
                    break;
                }
            }
        }

        return idGanador;
    }
};

int main() {
    vector<int> datos;
    int id;

    // 1. Leemos todos los identificadores desde la entrada estándar (cin)
    while (cin >> id) {
        datos.push_back(id);
    }

    // 2. Creamos la tabla con el tamaño exacto de los datos leídos
    int tamTabla = (!datos.empty()) ? datos.size() : 1;
    Tabla miTabla(tamTabla);

    // 3. Insertamos todos los datos en la tabla
    for (int x : datos) {
        miTabla.insertar(x);
    }

    // 4. Extraemos los 3 más frecuentes
    long long top1 = miTabla.extraerMayor();
    long long top2 = miTabla.extraerMayor();
    long long top3 = miTabla.extraerMayor();

    cout << "Tamano de la tabla usada: " << tamTabla << endl;
    cout << "Los 3 mas comunes son: " << top1 << ", " << top2 << ", " << top3 << endl;
    cout << "Resultado: " << (top1 * top2 * top3) << endl;

    return 0;
}