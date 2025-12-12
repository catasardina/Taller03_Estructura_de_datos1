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
class NodoBPlusBase {
public:
    int* claves;      
    int n_claves;     
    int orden;        
    bool es_hoja;

    NodoBPlusBase(int _orden, bool _hoja);
    virtual ~NodoBPlusBase();
};

class NodoBInterno : public NodoBPlusBase {
public:
//puntero de los nodos del arbol
    NodoBPlusBase** punteros; 

    NodoBInterno(int _orden);
    //indice del siguiente abajo
    int buscar_siguiente(int clave);
};

class NodoBHoja : public NodoBPlusBase {
public:
    NodoGrafo** datos;         
    NodoBHoja* siguiente_hoja; 

    NodoBHoja(int _orden);
};
//agregar aqui mismo lo de los archivos 