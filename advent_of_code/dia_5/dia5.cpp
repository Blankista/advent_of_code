#include <iostream>   
#include <vector>    
#include <list>       
#include <functional> 
#include <string>     
#include <sstream>    
using namespace std;

class HashTable {
private:
    vector<list<long long>> tabla;
    int capacidad;
    int numElementos;

    int hash(long long valor) const {
        return std::hash<long long>{}(valor) % capacidad;
    }

public:
    HashTable(int tam = 10007) {
        capacidad = tam;
        numElementos = 0;
        tabla.resize(capacidad);
    }

    bool insert(long long valor) {
        int pos = hash(valor);

        for (long long num : tabla[pos]) {
            if (num == valor)
                return false;
        }

        tabla[pos].push_back(valor);
        numElementos++;
        return true;
    }

    bool contains(long long valor) const {
        int pos = hash(valor);

        for (long long num : tabla[pos]) {
            if (num == valor)
                return true;
        }

        return false;
    }

    int size() const {
        return numElementos;
    }

    vector<long long> getElements() const {
    vector<long long> elementos;

    for (const auto& lista : tabla) {
        for (long long num : lista) {
            elementos.push_back(num);
        }
    }

    return elementos;
}

    long long sum() const {
        long long total = 0;

        for (const auto& lista : tabla) {
            for (long long num : lista) {
                total += num;
            }
        }

        return total;
    }
};


int main(){

    HashTable resultados;
    HashTable actual;

    resultados.insert(0);
    actual.insert(0);

    for(int i = 0; i < 3; i++){
        HashTable siguiente;
        
        vector<long long> elementos = actual.getElements();
        cout << "Pulsacion: " << i + 1 << endl;
        
        for(int j = 0; j < elementos.size(); j++){
            for(int k = 0; k < 9; k++){

                long long resultado;
                
                switch(k){
                    case 0:
                    //Aplicamos el botón [7]
                    resultado = elementos[j] * 10 + 7;
                    break;
                    
                    
                    case 1:
                    //Aplicamos el botón [*5]
                    resultado = elementos[j] * 5;
                    break;
                    
                    case 2: {
                    //Aplicamos el botón [1->9]
                    string numero = to_string(elementos[j]);
                    for(int p = 0; p < numero.length(); p++){
                        if(numero[p] == '1'){
                            numero[p] = '9';
                        }
                    }
                    resultado = stoll(numero);
                    break;
                }
                    
                    case 3:
                    //Aplicamos el botón [/3]
                    resultado = elementos[j] / 3;
                    break;
                    
                    case 4: {
                    //Aplicamos el botón [oct]
                    stringstream ss;
                    ss << oct << elementos[j];
                    string numoctal = ss.str();
                    resultado = stoll(numoctal);
                    break;
                    }
                    
                    case 5: {
                    //Aplicamos el botón [0 -> 5]
                    string num = to_string(elementos[j]);
                    for(int p = 0; p < num.length(); p++){
                        if(num[p] == '0'){
                            num[p] = '5';
                        }
                    }
                    resultado = stoll(num);
                    break;
                    }
                    
                    case 6:
                    //Aplicamos el botón [9]
                    resultado = elementos[j] * 10 + 9;
                    break;
                    
                    case 7:
                    //Aplicamos el botón [*9]
                    resultado = elementos[j] * 9;
                    break;
                    
                    case 8:
                    //Aplicamos el botón [bksp]
                    resultado = elementos[j] / 10;
                    break;

                }   
                resultados.insert(resultado);
                siguiente.insert(resultado);
            }

        }
        cout << "Valores distintos tras " << i + 1
     << " pulsaciones: " << resultados.size() << endl;
        actual = siguiente;
        
    }
    cout << resultados.sum() << endl;


    return 0;

}