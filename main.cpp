#include <iostream>
#include "sistema.h"

using namespace std;
//solo lo basico, deberia complilar
void menu() {
    cout << "=== SISTEMA DE ARCHIVOS (GRAFOS + B+ TREE) ===" << endl;
    cout << "1. Crear Directorio" << endl;
    cout << "2. Crear Archivo" << endl;
    cout << "3. Listar Contenido" << endl;
    cout << "4. Calcular Tamano Total (DFS)" << endl;
    cout << "5. Buscar Nodo (Debug)" << endl;
    cout << "0. Salir" << endl;
    cout << "Opcion: ";
}

int main() {
    // inicio en 5
    SistemaArchivos sistema(5); 
    //prueba de funcionamiento
    cout << "Inicializando sistema con datos de prueba..." << endl;
    sistema.crearDirectorio(1, -1); 
    sistema.crearDirectorio(10, 1); 
    sistema.crearDirectorio(20, 1);
    sistema.crearArchivo(101, 10, 5, 0, "foto_playa.jpg"); 
    sistema.crearArchivo(102, 10, 3, 0, "meme.png");      
    sistema.crearArchivo(201, 20, 10, 1, "tesis.docx");  +
    int op;
    do {
        menu();
        cin >> op;
        
        if (op == 1) {
            int id, idPadre;
            cout << "ID Nuevo Dir: "; cin >> id;
            cout << "ID Padre: "; cin >> idPadre;
            sistema.crearDirectorio(id, idPadre);
            cout << "Directorio creado." << endl;
        }
        else if (op == 2) {
            int id, idPadre, tam, tipo;
            string nom;
            cout << "ID Nuevo Archivo: "; cin >> id;
            cout << "ID Padre: "; cin >> idPadre;
            cout << "Tamano (MB): "; cin >> tam;
            cout << "Tipo (0-Img, 1-Doc, 2-Exe): "; cin >> tipo;
            cout << "Nombre: "; cin >> nom;
            sistema.crearArchivo(id, idPadre, tam, tipo, nom);
            cout << "Archivo creado." << endl;
        }
        else if (op == 3) {
            int id;
            cout << "ID Directorio a listar: "; cin >> id;
            sistema.listarContenido(id);
        }
        else if (op == 4) {
            int id;
            cout << "ID Directorio para calcular espacio: "; cin >> id;
            int total = sistema.calcularEspacioOcupado(id);
            cout << "Tamano total ocupado: " << total << " MB" << endl;
        }
        else if (op == 5) {
            int id;
            cout << "ID a buscar: "; cin >> id;
            NodoGrafo* n = sistema.buscarNodoGrafo(id);
            if(n) {
                cout << "Encontrado con " << sistema.getAccesos() << " accesos a disco." << endl;
                n->imprimirInfo();
            } else {
                cout << "No existe." << endl;
            }
        }
        
    } while (op != 0);

    return 0;
}