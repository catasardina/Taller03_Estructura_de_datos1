#include "sistema.h"

NodoGrafo::NodoGrafo(int _id) {
    id = _id;
    cantPadres = 0;
    maxPadres = 2; 
    padres = new int[maxPadres];
}

NodoGrafo::~NodoGrafo() {
    delete[] padres;
}

void NodoGrafo::agregarPadre(int idPadre) {
    if (cantPadres == maxPadres) {
        int nuevoMax = maxPadres * 2;
        int* temp = new int[nuevoMax];
        for(int i=0; i<cantPadres; i++) temp[i] = padres[i];
        delete[] padres;
        padres = temp;
        maxPadres = nuevoMax;
    }
    padres[cantPadres++] = idPadre;
}

//directorio
NodoDirectorio::NodoDirectorio(int _id) : NodoGrafo(_id) {
    cantHijos = 0;
    maxHijos = 5;
    hijos = new int[maxHijos];
}

NodoDirectorio::~NodoDirectorio() {
    delete[] hijos;
}

void NodoDirectorio::imprimirInfo() {
    cout << "[DIR] ID: " << id << " | Hijos: " << cantHijos << endl;
}

void NodoDirectorio::agregarHijo(int idHijo) {
    if (cantHijos == maxHijos) {
        int nuevoMax = maxHijos * 2;
        int* temp = new int[nuevoMax];
        for(int i=0; i<cantHijos; i++) temp[i] = hijos[i];
        delete[] hijos;
        hijos = temp;
        maxHijos = nuevoMax;
    }
    hijos[cantHijos++] = idHijo;
}
//archivo
NodoArchivo::NodoArchivo(int _id, int _tamano, int _tipo, string _nombre) 
    : NodoGrafo(_id) {
    tamano = _tamano;
    tipo = _tipo;
    nombre = _nombre;
}

void NodoArchivo::imprimirInfo() {
    string tipoStr = (tipo == 0) ? "Img" : (tipo == 1) ? "Doc" : "Otro";
    cout << "[FILE] ID: " << id << " | " << nombre << " | " << tamano << "MB" << endl;
}
//prueba
NodoBPlus::NodoBPlus(int _orden, bool _esHoja) {
    orden = _orden;
    esHoja = _esHoja;
    numClaves = 0;
    claves = new int[orden + 1];
    
    if (esHoja) {
        datos = new NodoGrafo*[orden + 1];
        hijosB = nullptr;
        siguienteHoja = nullptr;
    } else {
        hijosB = new NodoBPlus*[orden + 2];
        datos = nullptr;
        siguienteHoja = nullptr;
    }
}
NodoBPlus::~NodoBPlus() {
    delete[] claves;
    if(datos) delete[] datos;
    if(hijosB) delete[] hijosB;
}
//sistema implementacion
SistemaArchivos::SistemaArchivos(int _orden) {
    //raiz como hoja
    ordenArbol = _orden;
    raiz = new NodoBPlus(_orden, true);
    contadorAccesos = 0;
}

//busqueda
NodoGrafo* SistemaArchivos::buscarNodoGrafo(int clave) {
    contadorAccesos = 0;
    if (!raiz) return nullptr;
    NodoBPlus* actual = raiz;
    contadorAccesos++;
    
    while (!actual->esHoja) {
        int i = 0;
        while (i < actual->numClaves && clave >= actual->claves[i]) {
            i++;
        }
        actual = actual->hijosB[i];
        contadorAccesos++;
    }
    for (int i = 0; i < actual->numClaves; i++) {
        if (actual->claves[i] == clave) {
            return actual->datos[i];
        }
    }
    return nullptr;
}
//insercion, falta completar

void SistemaArchivos::insertarNodoGrafo(int clave, NodoGrafo* nodoGrafo) {
    if (buscarNodoGrafo(clave) != nullptr) {
        cout << "Error: ID duplicado." << endl;
        return;
    }
    NodoBPlus* actual = raiz;
    NodoBPlus* padre = nullptr;
    
    while (!actual->esHoja) {
        int i = 0;
        while (i < actual->numClaves && clave >= actual->claves[i]) {
            i++;
        }
        padre = actual;
        actual = actual->hijosB[i];
    }
    int pos = 0;
    while (pos < actual->numClaves && actual->claves[pos] < clave) {
        pos++;
    }

    for (int i = actual->numClaves; i > pos; i--) {
        actual->claves[i] = actual->claves[i-1];
        actual->datos[i] = actual->datos[i-1];
    }
    actual->claves[pos] = clave;
    actual->datos[pos] = nodoGrafo;
    actual->numClaves++;
    //desbordamiento
    if (actual->numClaves == ordenArbol) {
        if (actual == raiz) {
            NodoBPlus* nuevaRaiz = new NodoBPlus(ordenArbol, false);
            NodoBPlus* nuevaHoja = new NodoBPlus(ordenArbol, true);
            int mitad = ordenArbol / 2;
            
            actual->numClaves = mitad;
            nuevaHoja->numClaves = ordenArbol - mitad;
            for (int i = 0; i < nuevaHoja->numClaves; i++) {
                nuevaHoja->claves[i] = actual->claves[mitad + i];
                nuevaHoja->datos[i] = actual->datos[mitad + i];
            }
            actual->siguienteHoja = nuevaHoja;
            nuevaRaiz->claves[0] = nuevaHoja->claves[0]; // Clave promovida
            nuevaRaiz->numClaves = 1;
            nuevaRaiz->hijosB[0] = actual;
            nuevaRaiz->hijosB[1] = nuevaHoja;
            
            raiz = nuevaRaiz;
        } else {
             // completa no compila, si fuera otro caso se propaga hacia arriba
             cout << "Aviso: Nodo hoja lleno. Split completo no implementado en esta version demo." << endl;
        }
    }
}