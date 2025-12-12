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