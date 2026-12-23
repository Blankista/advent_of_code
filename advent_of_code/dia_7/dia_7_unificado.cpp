#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <stdexcept>
using namespace std;

// ============================================================
//  BSNode: el nodo del arbol
// ============================================================
template <typename T>
class BSNode{
    public:
        T elem;
        BSNode<T>* left;
        BSNode<T>* right;

        BSNode(T elem,BSNode<T>* left=nullptr, BSNode<T>* right=nullptr){
            this->elem = elem;
            this->left = left;
            this->right = right;
        }
};

// ============================================================
//  HashTable: la tabla hash (nombre -> nodo)
// ============================================================

// Entrada de la tabla: una pareja (clave, valor).
template <typename V>
class TableEntry {
    public:
        string key;
        V value;
        TableEntry(string key, V value){
            this->key = key;
            this->value = value;
        }
};

template <typename V>
class HashTable {

    private:
	int max;
	vector<TableEntry<V>>* table;

	int h(string key){
    		int suma = 0;
    		for (int i = 0; i < key.length(); i++) {
        	suma = suma + key[i];
    		}

    		return suma % max;
	}

    public:
        HashTable(int size){
		max = size;
		table = new vector<TableEntry<V>>[size];
	}


    	~HashTable() {
        	delete[] table;
    	}

	void insert(string key, V value) {
        	int cubeta = h(key); //cubeta es el indice de la tabla.

        	for (int i = 0; i < table[cubeta].size(); i++) {
            		if (table[cubeta][i].key == key) {
                		throw runtime_error("La llave '" + key + "' ya existe!");
            		}
        	}

        	table[cubeta].push_back(TableEntry<V>(key, value));
    	}

	V search(string key) {
		int cubeta = h(key);
		for(int i = 0; i<table[cubeta].size(); i++){
			if(key == table[cubeta][i].key){
				return table[cubeta][i].value;
			}
		}
		throw runtime_error("No se encuentra la llave");

	}
};

// ============================================================
//  Programa del dia 7
// ============================================================
struct Lugar{
    string nombre;
    int tipo;           //identificar si es at, from o between
    long long x, y;
    string nomA;
    string nomB;

    BSNode<Lugar>* siguiente;

    int estado;
    bool calculado;
    long long resx, resy;

    Lugar(){
        nombre = "";
        tipo = -1;
        x = 0;
        y = 0;
        nomA = "";
        nomB = "";
        siguiente = nullptr;
        estado = 0;
        calculado = false;
        resx = 0;
        resy = 0;
    }
};

class ArbolLug{

    private:
        BSNode<Lugar>* root;

        HashTable<BSNode<Lugar>*>* tabla;
        vector<BSNode<Lugar>*> todos;

        BSNode<Lugar>* obtener(string nombre){
            bool existe = false;
            for(int i=0;i<(int)todos.size();i++){
                if(todos[i]->elem.nombre == nombre){
                    existe = true;
                    break;
                }
            }
            if(existe == true){
                return tabla->search(nombre);
            }
            else{
                BSNode<Lugar>* nuevo = new BSNode<Lugar>(Lugar());
                nuevo->elem.nombre = nombre;
                tabla->insert(nombre, nuevo); //insertar en la tabla hash (key, value)
                todos.push_back(nuevo);
                return nuevo;
            }
        }

        bool evaluar(BSNode<Lugar>* ini){
            if(ini == nullptr){return false;}
            if(ini->elem.estado == 2){return ini->elem.calculado;}

            if(ini->elem.estado == 1){return false;}

            ini->elem.estado = 1; // en proceso

            BSNode<Lugar>* prueba = ini;
            while(prueba != nullptr && ini->elem.calculado == false){

                if(prueba->elem.tipo == 0){
                    ini->elem.resx = prueba->elem.x;
                    ini->elem.resy = prueba->elem.y;
                    ini->elem.calculado = true;
                }
                else if(prueba->elem.tipo == 1){
                    if(evaluar(prueba->left)){
                        ini->elem.resx = prueba->left->elem.resx + prueba->elem.x;
                        ini->elem.resy = prueba->left->elem.resy + prueba->elem.y;
                        ini->elem.calculado = true;
                    }
                }
                else if(prueba->elem.tipo == 2){
                   if (evaluar(prueba->left) && evaluar(prueba->right)) {
                        ini->elem.resx = (prueba->left->elem.resx + prueba->right->elem.resx) / 2;
                        ini->elem.resy = (prueba->left->elem.resy + prueba->right->elem.resy) / 2;
                        ini->elem.calculado = true;
                    }
                }
                prueba = prueba->elem.siguiente;
            }
            if(ini->elem.calculado == true){
                ini->elem.estado = 2;
            }
            else{ini->elem.estado = 0;}

            return ini->elem.calculado;
        }

    public:

        ArbolLug(){
            root = nullptr;
            tabla = new HashTable<BSNode<Lugar>*>(1009);
        }

        ~ArbolLug(){
            for(int i=0;i<(int)todos.size();i++){
                delete todos[i];
            }
            delete tabla;
        }

        void insert(Lugar l){
            BSNode<Lugar>* principal = obtener(l.nombre);
            BSNode<Lugar>* destino;

            if(principal->elem.tipo == -1){
                destino = principal;
                destino->elem.tipo = l.tipo;
                destino->elem.x = l.x;
                destino->elem.y = l.y;
                destino->elem.nomA = l.nomA;
                destino->elem.nomB = l.nomB;
            }
            else{
                destino = new BSNode<Lugar>(l);
                todos.push_back(destino);
                BSNode<Lugar>* ultimo = principal;
                while(ultimo->elem.siguiente != nullptr){
                    ultimo = ultimo->elem.siguiente;
                }
                ultimo->elem.siguiente = destino;
            }

            if(destino->elem.tipo == 1 || destino->elem.tipo ==2){
                destino->left = obtener(destino->elem.nomA);
            }
            if(destino->elem.tipo == 2){
                destino->right = obtener(destino->elem.nomB);
            }
        }

        bool resolver(string nombre, long long &x, long long &y){
            root = obtener(nombre);
            if(evaluar(root)){
                x = root->elem.resx;
                y = root->elem.resy;
                return true;
            }
            return false;
        }
};

int main(){
    ArbolLug arbol;
    string linea;

    while(getline(cin,linea)){
        vector<string> palabras;
        istringstream flujo(linea);
        string palabra;
        while(flujo >> palabra){
            palabras.push_back(palabra);
        }

    if(palabras.size()<4) continue;

    Lugar l;
    l.nombre = palabras[0];

    if (palabras[2] == "at") {
            // Forma:  X is at 123,456
            l.tipo = 0;
            string coords = palabras[3];
            int coma = coords.find(',');
            l.x = stoll(coords.substr(0, coma));
            l.y = stoll(coords.substr(coma + 1));
    }
    else if (palabras[2] == "between") {
            // Forma:  Z is between X and Y
            if (palabras.size() < 6) continue;
            l.tipo = 2;
            l.nomA = palabras[3];
            l.nomB = palabras[5];
        }
    else {
            // Forma:  Y is -2,+8 from X
            if (palabras.size() < 5) continue;
            l.tipo = 1;
            string coords = palabras[2];
            int coma = coords.find(',');
            l.x = stoll(coords.substr(0, coma));
            l.y = stoll(coords.substr(coma + 1));
            l.nomA = palabras[4];
        }
        arbol.insert(l);
    }

    long long x, y;
    if(arbol.resolver("SHOVEL",x,y)){
        cout << x << "," << y << endl;
    }
    else{
        cout << "No se pudo calcular el SHOVEL" << endl;
    }

    return 0;
}
