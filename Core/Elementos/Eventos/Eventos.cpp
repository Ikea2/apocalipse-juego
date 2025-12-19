#include "../Datos/Personas.h"
#include "Utils/Funciones.h" // Asegúrate de que este archivo contenga la declaración de setColorConsole
#include <Windows.h>
#include "../Datos/Recursos.h"
HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);

int riesgo_ataque = 1;

//(max - min + 1) + min

void evento_enfermedad() {
	int persona_aleatoria = rand() % id_counter;
	personas[persona_aleatoria].estado -= 1;
	if (personas[persona_aleatoria].estado == 2) {
		std::cout << "La persona ";
		SetConsoleTextAttribute(h, 5);
		std::cout << personas[persona_aleatoria].nombre;
		SetConsoleTextAttribute(h, 7);
		std::cout << " ha contraido una enfermedad/herida leve.\n";
	}
	else if (personas[persona_aleatoria].estado == 1) {
		std::cout << "La persona ";
		SetConsoleTextAttribute(h, 5);
		std::cout << personas[persona_aleatoria].nombre;
		SetConsoleTextAttribute(h, 7);
		std::cout << " ha contraido una enfermedad/herida grave.\n";
	}
	else {
		std::cout << "La persona ";
		SetConsoleTextAttribute(h, 5);
		std::cout << personas[persona_aleatoria].nombre;
		SetConsoleTextAttribute(h, 7);
		std::cout << " ha fallecido debido a su enfermedad/herida.\n";
	}
}

void evento_aleatorio() {
	int evento = rand() % 3;
	switch (evento) {
		case 1: 
			evento_enfermedad();
			break;
		case 2:
			
			break;
	}
}




void evento_decision() {
	int evento = rand() % 3;
	int opcion;
	int riesgo;
	switch (evento) {
		case 1: 
			std::cout << "\nUn hombre aparece en la puerta del refugio, exhausto y herido. Dice saber dónde hay comida…\n"<<"\nOpción A: Aceptarlo → +1 persona, riesgo de traición\n"<<"Opción B: Rechazarlo → nada pasa, pero pierdes oportunidad\n"<<"Opción C: Ayudar sin dejar entrar → pierdes medicina";
			std::cin >> opcion;
			riesgo = rand() % 2;
			switch(opcion) {
				case 'A':
					if (riesgo == 1) {
						persona newPerson;
						encontrar_persona(newPerson);
						personas[id_counter - 1] = newPerson;
						std::cout << "Has aceptado al hombre en el refugio. Ahora tienes una nueva persona: ";
						SetConsoleTextAttribute(h, 5);
						std::cout << newPerson.nombre << "\n";
						SetConsoleTextAttribute(h, 7);
					}
					else {
						std::cout << "El hombre te ha traicionado y robado recursos antes de irse.\n";
						recursos.comida -= 20;
						recursos.agua -= 15;
						recursos.medicina -= 5;
						std::cout << "Has perdido "; 
						SetConsoleTextAttribute(h, 12);
						std::cout << "20 ";
						SetConsoleTextAttribute(h, 7);
						std::cout << "de comida, ";
						SetConsoleTextAttribute(h, 12);
						std::cout << "15 ";
						SetConsoleTextAttribute(h, 7);
						std::cout << "de agua y ";
						SetConsoleTextAttribute(h, 12);
						std::cout << "5 ";
						SetConsoleTextAttribute(h, 7);
						std::cout << "de medicina.\n";
					}
					break;
				case 'B':
					std::cout << "Has rechazado al hombre. Nada ha cambiado.\n";
					break;
				case 'C':
					std::cout << "Has ayudado al hombre sin dejarlo entrar. Has perdido medicina y te ha regalado comida a cambio.\n";
					recursos.medicina -= 10;
					recursos.comida += 15;
					std::cout << "Comida ";
					SetConsoleTextAttribute(h, 10);
					std::cout << "+15 ";
					SetConsoleTextAttribute(h, 7);
					break;
				default:
					std::cout << "Opción no válida. No ha ocurrido nada.\n";
					break;
			}


			break;
		case 2:
			std::cout << "\nUna tos se extiende entre los miembros del refugio. Nadie sabe el origen";
			if (recursos.medicina >= 10) {
				std::cout << ", pero tienes medicina para tratar a los enfermos.\n";
				recursos.medicina -= 10;
				std::cout << "Has usado ";
				SetConsoleTextAttribute(h, 12);
				std::cout << "10 ";
				SetConsoleTextAttribute(h, 7);
				std::cout << "de medicina para tratar a los enfermos.\n";
			}
			else {
				std::cout << "\nNo tienes suficiente medicina para tratar a los enfermos.\n";
				std::cout << "Varios miembros del refugio han enfermado debido a la tos.\n\n";
				evento_enfermedad();
			}
			break;
		case 3:
			std::cout << "\nUn grupo de personas se acerca al refugio. Podrías reforzar las defensas, pero eso consumiría recursos.\n"<<"\nOpción A: Reforzar defensas → pierdes recursos pero reduces riesgo de ataque\n"<<"Opción B: No hacer nada → riesgo de ataque mayor\n";
			std::cin >> opcion;
			switch(opcion) {
				case 'A':
					recursos.agua -= 10;
					recursos.comida -= 10;
					std::cout << "Has reforzado las defensas del refugio. Has perdido ";
					SetConsoleTextAttribute(h, 12);
					std::cout << "10 ";
					SetConsoleTextAttribute(h, 7);
					std::cout << "de comida y ";
					SetConsoleTextAttribute(h, 12);
					std::cout << "10 ";
					SetConsoleTextAttribute(h, 7);
					std::cout << "de agua.\n";
					break;
				case 'B':
					std::cout << "No has hecho nada para reforzar las defensas. El riesgo de ataque ha aumentado.\n";
					riesgo_ataque += 1;
					break;
				default:
					std::cout << "Opción no válida. No ha ocurrido nada.\n";
					break;
			}
			break;
	}
}
