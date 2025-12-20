#include "Misiones.h"	
#include"Personas.h"
#include <fstream>
#include "Recursos.h"


/*
struct mision {
	int ID_unico;
	std::string descripcion;
	int dificultad;
	int recompensa_experiencia;
	int recompensa_recursos;
	int estado; // 0 = pendiente, 1 = en progreso, 2 = completada, 3 = fallida
};
*/


int mision_counter = 0;
int misiones_cumplidas = 0;
int defensas_exitosas = 0;

mision misiones[50];

void misiones_iniciales() {
	mision m1 = { 0, "Alamcenar 800 platos de comida", 2, 50, 0, 0 };
	mision m2 = { 1, "llegar a una poblacion de 40 personas", 3, 100, 0, 0 };
	mision m3 = { 2, "Defender el refugio de un ataque", 4, 150, 0, 0 };
	mision m4 = { 3, "Almacenar 500 armas", 4, 50, 0, 0 };
	mision m5 = { 4, "aguantar 100 anos", 3, 75, 0, 0 };
	misiones[0] = m1;
	misiones[1] = m2;
	misiones[2] = m3;
	mision_counter = 3;
}

void revCumplir_misiones() {
	for (int i = 0; i < mision_counter; i++) {
		if (misiones[i].estado == 2) continue; // ya cumplida
		switch (misiones[i].ID_unico) {
		case 0: // recolectar comida
			if (recursos.comida >= 800) {
				misiones[i].estado = 2; // cumplida
				setColorConsole(10);
				std::cout << "Mision cumplida: " << misiones[i].descripcion << "\n";
				setColorConsole(7);
				misiones_cumplidas++;
			}
			break;
		case 1: // rescatar sobrevivientes
			if (total_personas >= 40) { // asumiendo que empezamos con 2
				misiones[i].estado = 2; // cumplida
				setColorConsole(10);
				std::cout << "Mision cumplida: " << misiones[i].descripcion << "\n";
				setColorConsole(7);
				misiones_cumplidas++;
			}
			break;
		case 2: 
			if (defensas_exitosas >= 1) {
				misiones[i].estado = 2; // cumplida
				setColorConsole(10);
				std::cout << "Mision cumplida: " << misiones[i].descripcion << "\n";
				setColorConsole(7);
				misiones_cumplidas++;
			}
			break;
		case 3:
			if (recursos.armas >= 500) {
				misiones[i].estado = 2; // cumplida
				setColorConsole(10);
				std::cout << "Mision cumplida: " << misiones[i].descripcion << "\n";
				setColorConsole(7);
				misiones_cumplidas++;
			}
			break;
		case 4:
			if (dia >= 100) { // 100 anos
				misiones[i].estado = 2; // cumplida
				setColorConsole(10);
				std::cout << "Mision cumplida: " << misiones[i].descripcion << "\n";
				setColorConsole(7);
				misiones_cumplidas++;
			}
			break;
		}
	}
	if (misiones_cumplidas >= 5){
		setColorConsole(10);
		std::cout << "\n¡Felicidades! Has completado todas las misiones disponibles.\n"<<"\nHAS COMPLETADO EL JUEGO, GRACIAS POR JUGAR!\n\n";
		setColorConsole(7);
	   }
	
}

void mostrar_misiones() {
	system("cls");
	setColorConsole(2);
	std::cout << "\nMisiones actuales:\n\n";
	setColorConsole(7);
	for (int i = 0; i < mision_counter; i++) {
		setColorConsole(9);
		std::cout << "ID: ";
		setColorConsole(7);
		std::cout << misiones[i].ID_unico << "\n";
		setColorConsole(9);
		std::cout << "Descripcion: ";
		setColorConsole(7);
		std::cout << misiones[i].descripcion << "\n";
		setColorConsole(9);
		std::cout << "Dificultad: ";
		setColorConsole(7);
		std::cout << misiones[i].dificultad << "\n";
		setColorConsole(9);
		std::cout << "Recompensa de recursos: ";
		setColorConsole(7);
		switch (misiones[i].estado) {
		case 0: std::cout << "Pendiente\n"; break;
		case 1: std::cout << "En progreso\n"; break;
		case 2: std::cout << "Completada\n"; break;
		case 3: std::cout << "Fallida\n"; break;
		}
		std::cout << "-----------------------\n";
	}
	system("pause");
}







void guardar_misiones() { //guardar misiones en un archivo de texto
	std::ofstream file("save_misiones.txt");
	if (!file.is_open()) return;
	file << mision_counter << std::endl;
	for (int i = 0; i < mision_counter; i++) {
		file << misiones[i].ID_unico << std::endl;
		file << misiones[i].descripcion << std::endl;
		file << misiones[i].dificultad << std::endl;
		file << misiones[i].recompensa_experiencia << std::endl;
		file << misiones[i].recompensa_recursos << std::endl;
		file << misiones[i].estado << std::endl;
	}
	file.close();
}

void cargar_misiones() { //cargar misiones desde un archivo de texto
	std::ifstream file("save_misiones.txt");
	if (!file.is_open()) return;
	file >> mision_counter;
	file.ignore(); // Ignorar el salto de línea después del número
	for (int i = 0; i < mision_counter; i++) {
		file >> misiones[i].ID_unico;
		file.ignore(); // Ignorar el salto de línea después del número
		std::getline(file, misiones[i].descripcion);
		file >> misiones[i].dificultad;
		file >> misiones[i].recompensa_experiencia;
		file >> misiones[i].recompensa_recursos;
		file >> misiones[i].estado;
		file.ignore(); // Ignorar el salto de línea después del número
	}
	file.close();
}