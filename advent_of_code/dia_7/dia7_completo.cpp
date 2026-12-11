#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <sstream>
#include <cstdio>

using namespace std;

struct Nodo;

struct Definicion{
    int tipo;
    long long x, y;
    string nombreA;
    string nombreB;
    Nodo* hijoA;
    Nodo* hijoB;

};

struct Nodo{
    vector<Definicion> definiciones;

    bool calculado;
    long long resx,resy;
    int estado;
};

unordered_map<string, Nodo*> nodos;

Nodo* obtenerNodo(const string& nombre){
    if(nodos.find(nombre) == nodos.end()){
        Nodo* nuevo = new Nodo();
        nuevo->estado = 0;
        nuevo->calculado = false;
        nuevo->resx = 0;
        nuevo->resy = 0;
        nodos[nombre] = nuevo;
    }
    return nodos[nombre];
}

bool evaluar(Nodo* n){
    if(n==nullptr){
        return false;
    }

    if(n->estado == 2){
        return n->calculado;
    }

    if(n->estado == 1){
        return false;
    }

    n->estado = 1;

    for(int i=0;i<(int)n->definiciones.size();i++){
        Definicion& d = n->definiciones[i];

        if(d.tipo == 0){
            n->resx = d.x;
            n->resy = d.y;
            n->calculado = true;
        }

        else if(d.tipo == 1){
            if(evaluar(d.hijoA)){
                n->resx = d.hijoA->resx + d.x;
                n->resy = d.hijoA->resy + d.y;
                n->calculado = true;
            }
        }
    
        else{
            if(evaluar(d.hijoA) && evaluar(d.hijoB)){
                n->resx = (d.hijoA->resx + d.hijoB->resx) / 2;
                n->resy = (d.hijoA->resy + d.hijoB->resy) / 2;
                n->calculado = true;
            }
        }
        
        if(n->calculado) break;
    }
    n->estado = 2;
    return n->calculado;
}

int main(){

    string linea;
    while(getline(cin,linea)){
        vector<string> palabras;
        istringstream flujo(linea);
        string palabra;
        while(flujo >> palabra){
            palabras.push_back(palabra);
        }

        if(palabras.size() < 4) continue;

        string nombre = palabras[0];

        Definicion d;
        d.x = 0;
        d.y = 0;
        d.hijoA = nullptr;
        d.hijoB = nullptr;

        if(palabras[2] == "at"){
            d.tipo = 0;
            string coords = palabras[3];
            int coma = coords.find(',');
            d.x = stoll(coords.substr(0,coma));
            d.y = stoll(coords.substr(coma+1));
        }
        else if(palabras[2] == "between"){
            d.tipo = 2;
            d.nombreA = palabras[3];
            d.nombreB = palabras[5];
        }
        else{
            d.tipo = 1;
            string coords = palabras[2];
            int coma = coords.find(',');
            d.x = stoll(coords.substr(0,coma));
            d.y = stoll(coords.substr(coma+1));
            d.nombreA = palabras[4];
        }
        Nodo* nodo = obtenerNodo(nombre);
        nodo->definiciones.push_back(d);
    }

    for(auto par : nodos){
        Nodo* nodo = par.second;
        for(int i=0; i<(int)nodo->definiciones.size();i++){
            Definicion& d = nodo->definiciones[i];

            if(d.tipo == 1 || d.tipo == 2){
                if(nodos.find(d.nombreA) != nodos.end()){
                    d.hijoA = nodos[d.nombreA];
                }
            }

            if(d.tipo == 2){
                if(nodos.find(d.nombreB) != nodos.end()){
                    d.hijoB = nodos[d.nombreB];
                }
            }
        }
    }

    Nodo* raiz = nullptr;
    if(nodos.find("SHOVEL") != nodos.end()){
        raiz = nodos["SHOVEL"];
    }

    if(evaluar(raiz)){
        cout << raiz->resx << "," << raiz->resy << endl;
    }
    else{ cout << "No se pudo calcular SHOVEL" << endl; }

    for(auto par : nodos){
        delete par.second;
    }

    return 0;

}