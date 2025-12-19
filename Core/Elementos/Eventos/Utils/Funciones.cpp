#include "Funciones.h"
#include <Windows.h>
#include<iostream>
#include "../Eventos.h"
#include "../../Datos/Recursos.h"
#include <cstdlib>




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
            setColorConsole(14);
            std::cout << "Saliendo del juego. Hasta luego!\n";
            setColorConsole(7);
            exit(0);
            break;
        default:
            std::cout << "Opción no válida. Inténtalo de nuevo.\n";
            menu();
            break;
	}
    system("cls");

    if (opcion == 1) {
        setColorConsole(14);
		std::cout << "Bienvenido a la nueva partida!\n";
        setColorConsole(7);
    }
    else {
        setColorConsole(14);
		std::cout << "Partida cargada correctamente.\n";
        setColorConsole(7);
    }

    



}