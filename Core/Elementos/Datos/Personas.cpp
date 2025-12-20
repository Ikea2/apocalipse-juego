#include "Personas.h"
#include "../Eventos/Utils/Funciones.h"
#include "Recursos.h"
#include <fstream>
#include <iostream>
#include <string>
#include <limits>





/*
Roles: 
Lider
Medico
Guerrero
Ciudadado
*/



int id_counter = 2;
int total_personas = 2;

persona personas[99];

persona Lluanllo, Torrico;


void personas_iniciales() { //personas iniciales fijas
	Lluanllo = { 0, "Juanjo", 20, "Lider", 100, 100, 85, 3 };
	Torrico = { 1, "Torrico", 14, "Medico", 100, 100, 50, 3 };

	personas[0] = Lluanllo;
	personas[1] = Torrico;

	id_counter = 2;
}

void encontrar_persona() {  //evento aleatorio de encontarse una persona aleatoria
	persona newPerson;
	id_counter++;
	newPerson.nombre = random_name();
	newPerson.edad = rand() % (80 - 8 + 1) + 8;
	newPerson.energia = rand() % (100 - 40 + 1) + 40;
	newPerson.estado = rand() % (3 - 2 + 1) + 1;
	newPerson.fuerza = rand() % (100 - 30 + 1) + 30;
	newPerson.ID_unico = id_counter;
	newPerson.rol = random_rol();
	newPerson.vida = rand() % (100 - 50 + 1) + 50;
	personas[id_counter] = newPerson;
	total_personas++;
	std::cout << "\n Has encontrado a una nueva persona: ";
	setColorConsole(5);
	std::cout << newPerson.nombre << "\n";
	setColorConsole(7);
	system("pause");
}

void mostrar_personas() {
	bool hayVivos = false;
	for (int i = 0; i <= id_counter; i++) {
		if (personas[i].estado == 0) continue; // saltar muertos
		setColorConsole(9);
		std::cout << "ID " << personas[i].ID_unico << " . ";
		setColorConsole(7);
		std::cout << personas[i].nombre << std::endl;
		hayVivos = true;
	}
	if (!hayVivos) {
		std::cout << "No hay personas vivas para mostrar.\n";
	}
}


void curar_persona() { 
	//curar persona seleccionada
	system("cls");
	bool hayMedicos = false;
	if (id_counter == 0) {
		std::cout << "No hay personas en el refugio.\n";
		system("pause");
		return;
	}
	for (int i = 0; i < id_counter; i++) {
		if (personas[i].rol == "Medico" && personas[i].estado != 0) {
			hayMedicos = true;
			break;
		}
	}
	if (!hayMedicos) {
		std::cout << "No hay medicos en el refugio para curar personas.\n";
		system("pause");
		return;
	}
	
	std::string nombre_medico = personas[rand()% id_counter].nombre;
	while (personas[rand() % id_counter].rol != "Medico" && personas[rand() % id_counter].estado != 0) {
		nombre_medico = personas[rand() % id_counter].nombre;
	}

	setColorConsole(2);
	std::cout << "El medico " << nombre_medico << " esta listo para curar a una persona.\n";
	setColorConsole(7);

	mostrar_personas();
	int id_seleccionada;
	std::cout << "\nIngrese el ID de la persona que desea curar: ";
	std::cin >> id_seleccionada;
	if (std::cin.fail() || id_seleccionada < 0 || id_seleccionada >= id_counter) {
		std::cin.clear(); // Clear the error flag
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Discard invalid input
		std::cout << "ID invalido. Operacion cancelada.\n";
		system("pause");
		return;
	}
	if (personas[id_seleccionada].estado < 3) {
		if (recursos.medicina >= 5) {
			recursos.medicina -= 5;
			personas[id_seleccionada].estado += 1;
			std::cout << "La persona " << personas[id_seleccionada].nombre << " ha sido curada exitosamente.\n";
			std::cout << "Medicina restante: ";
			setColorConsole(9);
			std::cout << recursos.medicina << "\n";
			setColorConsole(7);
		}
		else {
			std::cout << "No hay suficiente medicina para curar a " << personas[id_seleccionada].nombre << ".\n";
		}
	}
	else {
		std::cout << "La persona " << personas[id_seleccionada].nombre << " no necesita ser curada.\n";

		system("pause");	
	}
}

void guardar_personas() { //guardar personas en un archivo de texto
	std::ofstream file("save_personas.txt");
	if (!file.is_open()) return;

	file << id_counter << std::endl;

	for(int i = 0; i < id_counter; i++) {
		file << personas[i].ID_unico << std::endl;
		file << personas[i].nombre << std::endl;
		file << personas[i].edad << std::endl;
		file << personas[i].rol << std::endl;
		file << personas[i].vida << std::endl;
		file << personas[i].energia << std::endl;
		file << personas[i].fuerza << std::endl;
		file << personas[i].estado << std::endl;
		file << total_personas << std::endl;
	}

	file.close();

}

void cargar_personas() {
	std::ifstream file("save_personas.txt");

	if (!file.is_open()) return;

	file >> id_counter;
	file.ignore();

	for(int i=0;i<id_counter;i++){
		file >> personas[i].ID_unico;
		file.ignore();
		file >> personas[i].nombre;
		file.ignore();
		file >> personas[i].edad;
		file.ignore();
		file >> personas[i].rol;
		file.ignore();
		file >> personas[i].vida;
		file.ignore();
		file >> personas[i].energia;
		file.ignore();
		file >> personas[i].fuerza;
		file.ignore();
		file >> personas[i].estado;
		file.ignore();
		file >> total_personas;
	}

	file.close();
}