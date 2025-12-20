#include "Funciones.h"
#include <Windows.h>
#include<iostream>
#include "../Eventos.h"
#include "../../Datos/Recursos.h"
#include <cstdlib>
#include "../../Datos/Personas.h"





void setColorConsole(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void menu() {
    int salir = false;
    setColorConsole(2); 
    std::cout << "\nApocalipse\n\n";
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
            personas_iniciales();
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

	mostrar_recursos();
    system("pause");
    system("cls");
    
    do {
        menu_recurrente();
    } while (salir == false);

    



}

void menu_recurrente() {
    system("cls");
    setColorConsole(2); 
    std::cout << "\nMenu Principal\n\n";
    setColorConsole(9);
    std::cout << "1. ";
    setColorConsole(7);
    std::cout << "Ver recursos\n";
    setColorConsole(9); 
    std::cout << "2. ";
    setColorConsole(7);
    std::cout << "Avanzar un dia\n";
    setColorConsole(9); 
    std::cout << "3. ";
    setColorConsole(7);
    std::cout << "Guardar partida\n";
    setColorConsole(9);
    std::cout << "4. ";
    setColorConsole(7);
    std::cout << "menu de acciones\n";
    setColorConsole(9); 
    std::cout << "5. ";
    setColorConsole(7);
    std::cout << "Salir\n";
    int opcion;
    std::cin >> opcion;
    switch (opcion) {
        case 1:
            mostrar_recursos();
            system("pause");
            break;
        case 2:
            tiempo();
            system("cls");
            setColorConsole(9);
            std::cout << "Has avanzado un día.\n";
            setColorConsole(7);
            system("pause");
            system("cls");
            evento_aleatorio();
            break;
        case 3:
            system("cls");
            setColorConsole(9);
            guardarPartida();
            std::cout << "Partida guardada correctamente.\n";
            setColorConsole(7);
            system("pause");
            break;
        case 4: 
			menu_acciones();
			break;
        case 5:
            setColorConsole(14);
            std::cout << "Saliendo del juego. Hasta luego!\n";
            setColorConsole(7);
            exit(0);
            break;

        default:
            std::cout << "Opción no válida. Inténtalo de nuevo.\n";
            break;
    }
}

void menu_acciones() {
	system("cls");
    setColorConsole(2);
    std::cout << "Menu\n\n";
    setColorConsole(9);
    std::cout << "1. ";
    setColorConsole(7);
    std::cout << "Curar personas\n";
    setColorConsole(9);
    std::cout << "2. ";
    setColorConsole(7);
    std::cout << "Fabricar municion\n";
    setColorConsole(9);
    std::cout << "3. ";
    setColorConsole(7);
    std::cout << "Fabricar medicinas\n";
    setColorConsole(9);
    std::cout << "4. ";
    setColorConsole(7);
    std::cout << "Mostrar personas actualmente vivas en el refugio\n";
    setColorConsole(9);
    std::cout << "5. ";
    setColorConsole(7);
    std::cout << "Volver atras\n";
	int opcion;
	std::cin >> opcion;
    switch (opcion) {
	    case 1: 
            curar_persona();
            system("pause");
			break;
        case 2:
            //fabricar municion
			system("pause");
            break;
        case 3:
			//fabricar medicinas
            system("pause");
            break;
        case 4:
			//menu de mostrar personas y despues seleccionar una para ver sus stats
            break;
		case 5:
			menu_recurrente();
			break;
        default:
            std::cout << "Opción no válida. Inténtalo de nuevo.\n";
			system("pause");
			menu_acciones();
			break;
    }
}