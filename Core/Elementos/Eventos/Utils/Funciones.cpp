#include "Funciones.h"
#include <Windows.h>
#include<iostream>
#include "../Eventos.h"
#include "../../Datos/Recursos.h"
#include <cstdlib>
#include "../../Datos/Personas.h"
#include <limits>
#include "../../Datos/Misiones.h"


int salir = false;


void setColorConsole(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void menu() {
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
    std::cout << "Salir\n\n";
    int opcion;
    std::cin >> opcion;
    switch (opcion) {
        case 1:
            std::cout << "Nueva partida iniciada.\n";
            personas_iniciales();
			misiones_iniciales();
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
    std::cout << "Avanzar un ano\n";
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
    std::cout << "Salir\n\n";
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
            std::cout << "Has avanzado un ano.\n";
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

void menu_personajes() {
    system("cls");
    setColorConsole(2);
    std::cout << "Menu de Personajes\n\n";
    setColorConsole(9);
    std::cout << "1. ";
    setColorConsole(7);
    std::cout << "Mostrar todas las personas\n";
    setColorConsole(9);
    std::cout << "2. ";
    setColorConsole(7);
    std::cout << "Volver atras\n\n";
    int opcion;
    std::cin >> opcion;
    switch (opcion) {
    case 1: {
        mostrar_personas();
        std::cout << "\nDigite el ID de la persona que desea ver sus ";
        setColorConsole(9);
        std::cout << "stats: ";
        int id_seleccionada;
        std::cin >> id_seleccionada;
        bool id_valido = false;

        for (int i = 0; i <= id_counter; i++) {
            if (personas[i].ID_unico == id_seleccionada) {
                id_valido = true;
                setColorConsole(9);
                std::cout << "\nNombre: ";
                setColorConsole(7);
                std::cout << personas[i].nombre << "\n";
                setColorConsole(9);
                std::cout << "Edad: ";
                setColorConsole(7);
                std::cout << personas[i].edad << "\n";
                setColorConsole(9);
                std::cout << "Rol: ";
                setColorConsole(7);
                std::cout << personas[i].rol << "\n";
                setColorConsole(9);
                std::cout << "Vida: ";
                setColorConsole(7);
                std::cout << personas[i].vida << "\n";
                setColorConsole(9);
                std::cout << "Energia: ";
                setColorConsole(7);
                std::cout << personas[i].energia << "\n";
                setColorConsole(9);
                std::cout << "Fuerza: ";
                setColorConsole(7);
                std::cout << personas[i].fuerza << "\n";
                setColorConsole(9);
                std::cout << "Estado de salud (1-3): ";
                setColorConsole(7);
                std::cout << personas[i].estado << "\n\n";
				if (personas[i].viaje == 0) {
                    setColorConsole(9);
                    std::cout << "Ubicacion: ";
                    setColorConsole(7);
                    std::cout << "En el refugio\n";
                } else {
                    setColorConsole(9);
                    std::cout << "Ubicacion: ";
                    setColorConsole(7);
                    std::cout << "En una mision\n";
                }
              
            }
        }

        if (!id_valido) {
            std::cout << "ID invalido. Volviendo al menu de personajes.\n";
            system("pause");
            menu_personajes();
        }
		system("pause");
        break;
    }
    case 2:
        menu_acciones();
        break;
    default:
        std::cout << "Opción no válida. Inténtalo de nuevo.\n";
        system("pause");
        menu_personajes();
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
    std::cout << "Ver las misiones actuales\n";
    setColorConsole(9);
    std::cout << "6. ";
    setColorConsole(7);
    std::cout << "Buscar comida\n";
    std::cout << "7. ";
    setColorConsole(7);
    std::cout << "Buscar agua\n";
	setColorConsole(9);
    std::cout << "8. ";
    setColorConsole(7);
    std::cout << "Volver atras\n\n";
	int opcion;
	std::cin >> opcion;
    switch (opcion) {
	    case 1: 
            curar_persona();
            system("pause");
			break;
        case 2:
            fabricar_armas();
			system("pause");
            break;
        case 3:
			//fabricar medicinas
            system("pause");
            break;
        case 4:
            menu_personajes();
            break;
        case 5:
			mostrar_misiones();
            break;
        case 6:
            buscar_comida();
            break;
        case 7:
			//buscar agua
            break;
		case 8:
			menu_recurrente();
			break;
        default:
            std::cout << "Opción no válida. Inténtalo de nuevo.\n";
			system("pause");
			menu_acciones();
			break;
    }
}

