#pragma once
#include <string>

struct mision {
	int ID_unico;
	std::string descripcion;
	int dificultad;
	int recompensa_experiencia;
	int recompensa_recursos;
	int estado; // 0 = pendiente, 1 = en progreso, 2 = completada, 3 = fallida
};

void misiones_iniciales();

extern int mision_counter;
extern mision misiones[50];
extern int defensas_exitosas;

void guardar_misiones();
void cargar_misiones();
void revCumplir_misiones();
void mostrar_misiones();
