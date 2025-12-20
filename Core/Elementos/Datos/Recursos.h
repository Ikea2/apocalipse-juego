#pragma once
#include "Personas.h"

struct recurso {
	int comida;
	int agua;
	int medicina;
	int armas;
	int uso_comida;
	int uso_agua;

};

std::string random_name();
std::string random_rol();
void tiempo(); 
void mostrar_recursos();

void guardar_recursos();
void cargar_recursos();
void guardar_estado();
void cargar_estado();
void fabricar_armas();
void buscar_comida();

void guardarPartida();	
void cargarPartida();


extern recurso recursos;
extern int dia;
