#ifndef SISTEMA_H
#define SISTEMA_H

#include <iostream>
#include <string>

using namespace std;
//Grafo :)
class NodoGrafo {
protected:
    int id;
    int* padres;     
    int cantPadres;
    int maxPadres;

public:
    NodoGrafo(int _id);
    virtual ~NodoGrafo();
    int getId(){ return id; }
    
    
    void agregarPadre(int idPadre);
    virtual bool esDirectorio() = 0; 
    virtual void imprimirInfo() = 0;
};
class NodoDirectorio : public NodoGrafo {
private:
    int* hijos;       
    int cantHijos;
    int maxHijos;

public:
    NodoDirectorio(int _id);
    ~NodoDirectorio();
    bool esDirectorio() override { return true; }
    void imprimirInfo() override;
    void agregarHijo(int idHijo);
    int* getListaHijos() { return hijos; }
    int getCantHijos() { return cantHijos; }
};

class NodoArchivo : public NodoGrafo {
private:
    int tamano;
    int tipo;
    string nombre;

public:
    NodoArchivo(int _id, int _tamano, int _tipo, string _nombre);
    bool esDirectorio() override { return false; }
    void imprimirInfo() override;
    int getTamano() { return tamano; }
    string getNombre() { return nombre; }
};

//ARbol
class NodoBPlus {
public:
    int* claves;      
    int numClaves;
    bool esHoja;
    int orden;        
    // para internos
    NodoBPlus** hijosB; 
    //hojas
    NodoGrafo** datos; 
    NodoBPlus* siguienteHoja;

    NodoBPlus(int _orden, bool _esHoja);
    ~NodoBPlus();
};


//Archivos 
class SistemaArchivos {
private:
    NodoBPlus* raiz;
    int ordenArbol;
    int contadorAccesos;

    //metodos del arbol
    void insertarEnNodo(NodoBPlus* nodo, int clave, NodoGrafo* valor, NodoBPlus* hijoDerecho);
    void partirNodo(NodoBPlus* nodo, NodoBPlus* padre, int indexHijoEnPadre);
    NodoBPlus* buscarPadre(NodoBPlus* actual, NodoBPlus* hijo);

public:
    SistemaArchivos(int _orden);
    
    //insertar
    void insertarNodoGrafo(int clave, NodoGrafo* nodoGrafo);
    NodoGrafo* buscarNodoGrafo(int clave);
    //crear
    void crearDirectorio(int id, int idPadre);
    void crearArchivo(int id, int idPadre, int peso, int tipo, string nombre);
    //otros
    void listarContenido(int idDirectorio);
    int calcularEspacioOcupado(int idDirectorio);
    
    int getAccesos() { return contadorAccesos; }
};

#endif