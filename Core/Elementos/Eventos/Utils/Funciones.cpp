#include "Funciones.h"
#include <Windows.h>
#include<iostream>
#include "../Eventos.h"
#include "../../Datos/Recursos.h"



void setColorConsole(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void menu() {
    setColorConsole(2); 
    std::cout << "\nMenu\n\n";
	setColorConsole(9);
	std::cout << "1. ";
    setColorConsole(7);
    std::cout << "Iniciar nueva partida\n";
    setColorConsole(9); 
    std::cout << "2. ";
    setColorConsole(7);
    std::cout << "Cargar partida\n";
    setColorConsole(9); 
    std::cout << "3. ";
    setColorConsole(7);
    std::cout << "Salir\n";
    int opcion;
    std::cin >> opcion;
    switch (opcion) {
        case 1:
            std::cout << "Nueva partida iniciada.\n";
            break;
        case 2:
            std::cout << "Cargando partida...\n";
            cargarPartida();
            break;
        case 3:
            std::cout << "Saliendo del juego. Hasta luego!\n";
            exit(0);
            break;
        default:
            std::cout << "Opción no válida. Inténtalo de nuevo.\n";
            menu();
            break;
	}

}