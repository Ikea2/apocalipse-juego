#pragma once
#include "../Eventos/Utils/Funciones.h"

#include <string>





struct persona {
	int ID_unico;
	std::string nombre;
	int edad;
	std::string rol;
	int vida;
	int energia;
	int fuerza;
	int estado;
	int viaje = 0; // 0 = en el refugio, 1 = en mision
};

extern int id_counter;
extern persona personas[99];
extern int total_personas;

void personas_iniciales();
void encontrar_persona();
void curar_persona();
void mostrar_personas();



void guardar_personas();
void cargar_personas();
