#include <iostream>
#include <vector>
#include <list>

using namespace std;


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

    Tabla(int tam) : TAM(tam) {
        tabla.resize(TAM);
    }

    void insertar(int id) {
        int idx = fun(id);
        

        for (auto& nodo : tabla[idx]) {
            if (nodo.id == id) {
                nodo.frecuencia++; 
                return;
            }
        }
        

        tabla[idx].push_back({id, 1});
    }


    int extraerMayor() {
        int maxFrec = -1;
        int idGanador = -1;
        int idxGanador = -1;


        for (int i = 0; i < TAM; i++) {
            for (auto& nodo : tabla[i]) {
                if (nodo.frecuencia > maxFrec) {
                    maxFrec = nodo.frecuencia;
                    idGanador = nodo.id;
                    idxGanador = i;
                }
            }
        }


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

    Tabla miTabla(101); 


    vector<int> entrada = {
        57, 57, 55, 57, 76, 78, 57, 45, 43, 78, 
        43, 76, 43, 78, 57, 45, 57, 76, 43, 43, 76
    };


    for (int id : entrada) {
        miTabla.insertar(id);
    }


    long long top1 = miTabla.extraerMayor();
    long long top2 = miTabla.extraerMayor();
    long long top3 = miTabla.extraerMayor();

    cout << "Los 3 mas comunes son: " << top1 << ", " << top2 << ", " << top3 << endl;
    cout << "Resultado de la multiplicacion: " << (top1 * top2 * top3) << endl;

    return 0;
}			

	
