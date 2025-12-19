#include "../Datos/Personas.h" 
#include "Utils/Funciones.h" // Asegurate de que este archivo contenga la declaracion de setColorConsole
#include <Windows.h>
#include "../Datos/Recursos.h"
HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);

int riesgo_ataque = 1;

//(max - min + 1) + min    

void evento_enfermedad() {
	int persona_aleatoria = rand() % id_counter;
	while (personas[persona_aleatoria].estado == 0) {
		persona_aleatoria = rand() % id_counter;
	}
	personas[persona_aleatoria].estado -= 1;
	if (personas[persona_aleatoria].estado == 2) {
		system("cls");
		std::cout << "La persona ";
		SetConsoleTextAttribute(h, 5);
		std::cout << personas[persona_aleatoria].nombre;
		SetConsoleTextAttribute(h, 7);
		std::cout << " ha contraido una enfermedad/herida leve.\n";
		system("pause");
		system("cls");
	}
	else if (personas[persona_aleatoria].estado == 1) {
		system("cls");
		std::cout << "La persona ";
		SetConsoleTextAttribute(h, 5);
		std::cout << personas[persona_aleatoria].nombre;
		SetConsoleTextAttribute(h, 7);
		std::cout << " ha contraido una enfermedad/herida grave.\n";
		system("pause");
		system("cls");
	}
	else {
		system("cls");
		std::cout << "La persona ";
		SetConsoleTextAttribute(h, 5);
		std::cout << personas[persona_aleatoria].nombre;
		SetConsoleTextAttribute(h, 7);
		std::cout << " ha fallecido debido a su enfermedad/herida.\n";
		total_personas -= 1;
		system("pause");
		system("cls");
	}
}


void evento_decision() {
	int evento = rand() % 3;
	int opcion;
	int riesgo;
	switch (evento) {
	case 0:
		system("cls");
		std::cout << "\nUn hombre aparece en la puerta del refugio, exhausto y herido. Dice saber donde hay comida…\n" << "\nOpcion 1: Aceptarlo -> +1 persona, riesgo de traicion\n" << "Opcion 2: Rechazarlo -> nada pasa, pero pierdes oportunidad\n" << "Opcion 3: Ayudar sin dejar entrar -> pierdes medicina";
		std::cin >> opcion;
		riesgo = rand() % 2;
		switch (opcion) {
		case 1:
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
		case 2:
			std::cout << "Has rechazado al hombre. Nada ha cambiado.\n";
			break;
		case 3:
			std::cout << "Has ayudado al hombre sin dejarlo entrar. Has perdido medicina y te ha regalado comida a cambio.\n";
			recursos.medicina -= 10;
			recursos.comida += 15;
			std::cout << "Comida ";
			SetConsoleTextAttribute(h, 10);
			std::cout << "+15 ";
			SetConsoleTextAttribute(h, 7);
			break;
		default:
			std::cout << "Opcion no valida. No ha ocurrido nada.\n";
			break;
		}

		system("pause");
		system("cls");
		break;
	case 1:
		system("cls");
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

		system("pause");
		system("cls");
		break;

	case 2:
		system("cls");
		std::cout << "\nUn grupo de personas se acerca al refugio. Podrias reforzar las defensas, pero eso consumiria recursos.\n" << "\nOpcion 1: Reforzar defensas -> pierdes recursos pero reduces riesgo de ataque\n" << "Opcion 2: No hacer nada -> riesgo de ataque mayor\n";
		std::cin >> opcion;
		switch (opcion) {
		case 1:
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
		case 2:
			std::cout << "No has hecho nada para reforzar las defensas. El riesgo de ataque ha aumentado.\n";
			riesgo_ataque += 1;
			break;
		default:
			std::cout << "Opcion no valida. No ha ocurrido nada.\n";
			break;
		}
		system("pause");
		system("cls");
		break;
	}
}

void evento_aleatorio() {
	int evento = rand() % 2;
	switch (evento) {
	case 0:
		evento_enfermedad();
		break;
	case 1:
		evento_decision();
		break;
	}
}
