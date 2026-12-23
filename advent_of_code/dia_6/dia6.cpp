#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <stdexcept>
#include <queue>
#include <climits>
#include <algorithm>

using namespace std;

void ProcesarConexion(const string& linea,
                      unordered_map<int, vector<int>>& grafo) {
    size_t pos = linea.find('-');
    if (pos == string::npos) return; // Ignora líneas vacías o inválidas

    int idPrincipal = stoi(linea.substr(0, pos));
    stringstream ss(linea.substr(pos + 1));
    string num;

    while (getline(ss, num, ',')) {
        if (num.empty() || num == "\r") continue;
        int idConexion = stoi(num);

        grafo[idPrincipal].push_back(idConexion);
        grafo[idConexion].push_back(idPrincipal);
    }
}

void leerGrafo(const string& nombreArchivo,
               unordered_map<int, vector<int>>& grafo) {
    ifstream archivo(nombreArchivo);

    if (!archivo.is_open()) {
        throw runtime_error("No se pudo abrir el archivo: " + nombreArchivo);
    }

    string linea;
    while (getline(archivo, linea)) {
        ProcesarConexion(linea, grafo);
    }

    archivo.close();
}

unordered_map<int, int> calcularDistancias(
    int inicio,
    const unordered_map<int, vector<int>>& grafo) {

    unordered_map<int, int> distancias;
    queue<int> cola;

    distancias[inicio] = 0;
    cola.push(inicio);

    while (!cola.empty()) {
        int actual = cola.front();
        cola.pop();

        auto it = grafo.find(actual);
        if (it == grafo.end()) continue;

        for (int vecino : it->second) {
            if (distancias.find(vecino) == distancias.end()) {
                distancias[vecino] = distancias[actual] + 1;
                cola.push(vecino);
            }
        }
    }

    return distancias;
}

int nodoMasLejano(const unordered_map<int, int>& distancias) {
    int lejano = -1;
    int maxDist = -1;

    for (const auto& elemento : distancias) {
        if (elemento.second > maxDist) {
            maxDist = elemento.second;
            lejano = elemento.first;
        }
    }

    return lejano;
}

int EncontrarCentro(const unordered_map<int, vector<int>>& grafo) {
    if (grafo.empty()) return -1;

    // 1. Primer BFS desde cualquier nodo para encontrar una esquina
    int inicio = grafo.begin()->first;
    auto distInicial = calcularDistancias(inicio, grafo);
    int esquina1 = nodoMasLejano(distInicial);

    // 2. Segundo BFS desde esquina1 para encontrar la esquina opuesta
    auto dist1 = calcularDistancias(esquina1, grafo);
    int esquina2 = nodoMasLejano(dist1);

    // 3. Tercer BFS desde esquina2
    auto dist2 = calcularDistancias(esquina2, grafo);

    // El centro minimiza la distancia máxima hacia ambas esquinas opuestas
    int menorMaximo = INT_MAX;
    int centro = -1;

    for (const auto& elemento : grafo) {
        int nodo = elemento.first;
        int maxDist = max(dist1[nodo], dist2[nodo]);

        if (maxDist < menorMaximo) {
            menorMaximo = maxDist;
            centro = nodo;
        }
    }

    return centro;
}

int main() {
    try {
        unordered_map<int, vector<int>> grafo;

        leerGrafo("input.txt", grafo);

        int centro = EncontrarCentro(grafo);
        cout << "La luz central es: " << centro << endl;
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}
