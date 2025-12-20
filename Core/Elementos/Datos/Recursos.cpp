#include "Recursos.h"
#include <stdlib.h>
#include <time.h>
#include "Personas.h"
#include <fstream>
#include "../Eventos/Utils/Funciones.h"
#include "../Eventos/Eventos.h"
#include "Misiones.h"


   
int dia = 1;

recurso recursos = { 500, 300, 50, 200, 2, 2 };


std::string random_name() {
	
	std::string nombre;
	int numero = rand() % 30;

    switch (numero) {
    case 1: nombre = "Axel"; break;
    case 2: nombre = "Blaze"; break;
    case 3: nombre = "Cyra"; break;
    case 4: nombre = "Dax"; break;
    case 5: nombre = "Elara"; break;
    case 6: nombre = "Finn"; break;
    case 7: nombre = "Galen"; break;
    case 8: nombre = "Hera"; break;
    case 9: nombre = "Icarus"; break;
    case 10: nombre = "Juno"; break;
    case 11: nombre = "Kael"; break;
    case 12: nombre = "Lyra"; break;
    case 13: nombre = "Milo"; break;
    case 14: nombre = "Nova"; break;
    case 15: nombre = "Orin"; break;
    case 16: nombre = "Pax"; break;
    case 17: nombre = "Quinn"; break;
    case 18: nombre = "Rhea"; break;
    case 19: nombre = "Soren"; break;
    case 20: nombre = "Talia"; break;
    case 21: nombre = "Ulric"; break;
    case 22: nombre = "Vera"; break;
    case 23: nombre = "Wyatt"; break;
    case 24: nombre = "Xena"; break;
    case 25: nombre = "Yara"; break;
    case 26: nombre = "Zane"; break;
    case 27: nombre = "Aris"; break;
    case 28: nombre = "Bryn"; break;
    case 29: nombre = "Cato"; break;
    case 30: nombre = "Dione"; break;
    default: nombre = "Unknown"; break;
    }

    return nombre;
}

std::string random_rol() {
    
	std::string rol;
	int nuemro = rand() % 3;
    switch (nuemro) {
    case 1: rol = "Ciudadano"; break;
    case 2: rol = "Medico"; break;
    case 3: rol = "Guerrero"; break;
    }

	return rol;

}

void tiempo() {
	dia++;
    for (int i = 0; i < id_counter; i++) {
        personas[i].edad += 1;
        personas[i].energia += 10;
		personas[i].vida += 5; 
        if (personas[i].edad >= 80) {
            std::cout << "\nLa persona ";
            setColorConsole(4);
            std::cout << personas[i].nombre;
            setColorConsole(7);
            std::cout << " ha muerto a causa de su avanzada edad.";
        }
		if (total_personas <= 0) {
            system("cls");
            setColorConsole(4);
            std::cout << "Todas las personas han muerto. Fin del juego.\n";
            setColorConsole(7);
            system("pause");
            exit(0);
        }

    }

    for (int j = 0; j < id_counter; j++) {
        recursos.comida -= 1;
		recursos.agua -= 1; 
    }
    if (recursos.agua <= 0) {
        system("cls");
        setColorConsole(14);
        std::cout << "se ha acabado el agua, esto podria causar enfermedades";
        setColorConsole(7);
        system("pause");
        evento_enfermedad();
    }
    if (recursos.comida <= 0) {
        system("cls");
        setColorConsole(14);
        std::cout << "se ha acabado la comida, esto podria causar enfermedades";
        setColorConsole(7);
        system("pause");
        evento_enfermedad();
    }
    
    revCumplir_misiones();

}

void mostrar_recursos() {
    system("cls");
    setColorConsole(1);
    std::cout << "\nRecursos actuales:\n\n";
	setColorConsole(2);
    std::cout << "Comida: ";
    setColorConsole(7);
    std::cout << recursos.comida << "\n";
	setColorConsole(2);
    std::cout << "Agua: ";
    setColorConsole(7);
	std::cout << recursos.agua << "\n";
    setColorConsole(2);
    std::cout << "Medicina: ";
	setColorConsole(7);
    std::cout << recursos.medicina << "\n";
    setColorConsole(2);
    std::cout << "Armas: ";
    setColorConsole(7);
	std::cout << recursos.armas << "\n";
    setColorConsole(2);
	std::cout << "personas: ";
	setColorConsole(7);
    std::cout << total_personas << "\n";
	setColorConsole(2);
	std::cout << "Ano actual: ";
	setColorConsole(7);
	std::cout << dia << "\n";
	setColorConsole(2);
    std::cout << "Uso diario de comida por persona: ";
    setColorConsole(7);
    std::cout << recursos.uso_comida << "\n";
    setColorConsole(2);
    std::cout << "Uso diario de agua por persona: ";
    setColorConsole(7);
	std::cout << recursos.uso_agua << "\n\n";

}

void guardar_recursos() {
    std::ofstream file("save_recursos.txt");
    if (!file.is_open()) return;
    file << recursos.comida << std::endl;
    file << recursos.agua << std::endl;
    file << recursos.medicina << std::endl;
    file << recursos.armas << std::endl;
    file << recursos.uso_comida << std::endl;
    file << recursos.uso_agua << std::endl;
    file.close();
}  

void cargar_recursos() {
    std::ifstream file("save_recursos.txt");
    if (!file.is_open()) return;
    file >> recursos.comida;
    file >> recursos.agua;
    file >> recursos.medicina;
    file >> recursos.armas;
    file >> recursos.uso_comida;
    file >> recursos.uso_agua;
    file.close();
}

void guardar_estado() {
	std::ofstream file("save_estado.txt");
	file << dia;
	file.close();
}

void cargar_estado() {
    std::ifstream file("save_estado.txt");
    file >> dia;
    file.close();
}

void guardarPartida() {
    guardar_personas();
    guardar_recursos();
    guardar_estado();
	guardar_misiones();
    
}

void cargarPartida() {
    cargar_personas();
    cargar_recursos();
    cargar_estado();
	cargar_misiones();
}

void fabricar_armas() {
	system("cls");
    std::cout << "armas actuales: ";
	setColorConsole(5);
	std::cout << recursos.armas << "\n";
    setColorConsole(7);
    int cantidad;
    std::cout << "Ingrese la cantidad de armas a fabricar (cada 5 unidades consume 10 de comida y 5 de agua): ";
    std::cin >> cantidad;
    if (std::cin.fail() || cantidad <= 0) {
        std::cin.clear(); // Clear the error flag
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Discard invalid input
        std::cout << "Cantidad invalida. Operacion cancelada.\n";
        system("pause");
        return;
    }
    int comida_necesaria = (cantidad / 5) * 10;
    int agua_necesaria = (cantidad / 5) * 5;
    if (recursos.comida >= comida_necesaria && recursos.agua >= agua_necesaria) {
        recursos.comida -= comida_necesaria;
        recursos.agua -= agua_necesaria;
        recursos.armas += cantidad;
        std::cout << "Has fabricado " ;
        setColorConsole(5);
        std::cout << cantidad ;
        setColorConsole(7);
        std::cout << " municiones.\n";
        std::cout << "Comida restante: ";
        setColorConsole(9);
        std::cout << recursos.comida << "\n";
        setColorConsole(7);
        std::cout << "Agua restante: ";
        setColorConsole(9);
        std::cout << recursos.agua << "\n";
        setColorConsole(7);
        std::cout << "Armas actuales: ";
        setColorConsole(5);
        std::cout << recursos.armas << "\n";
        setColorConsole(7);
    }
    else {
        std::cout << "No hay suficientes recursos para fabricar esa cantidad de municiones.\n";
	}
	
}

void buscar_comida() {
	system("cls");
	setColorConsole(14);
	std::cout << "Elige a la persona que enviaras a buscar comida\n\n";
	setColorConsole(7);
	mostrar_personas();
	std::cout << "\nIngrese el ID de la persona que desea enviar: ";
	int id_seleccionada;
	std::cin >> id_seleccionada;
    if (std::cin.fail() || id_seleccionada < 0 || id_seleccionada >= id_counter) {
        std::cin.clear(); // Clear the error flag
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Discard invalid input
        std::cout << "ID invalido. Operacion cancelada.\n";
        system("pause");
        return;
	}
	personas[id_seleccionada].viaje = 1; // marcar como en mision
	setColorConsole(5);
	std::cout << personas[id_seleccionada].nombre;
	setColorConsole(7);
	std::cout << " ha salido a buscar comida...\n";
	system("pause");
    int exito = rand() % 2;
    if (exito == 1) {
        int comida_encontrada = rand() % 50 + 10;
        recursos.comida += comida_encontrada;
        std::cout << "Has encontrado " ;
        setColorConsole(10);
        std::cout << comida_encontrada ;
        setColorConsole(7);
        std::cout << " de comida.\n";
    }
    else {
        std::cout << "No has encontrado nada de comida.\n";
	}
}