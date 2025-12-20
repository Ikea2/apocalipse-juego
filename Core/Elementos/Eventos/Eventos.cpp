#include "../Datos/Personas.h" 
#include "Utils/Funciones.h" // Asegurate de que este archivo contenga la declaracion de setColorConsole
#include <Windows.h>
#include "../Datos/Recursos.h"
#include "../Datos/Misiones.h"
HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);

int riesgo_ataque = 1;

//(max - min + 1) + min    

void evento_enfermedad() {
	int persona_aleatoria = rand() % id_counter;
	while (personas[persona_aleatoria].estado == 0) {
		persona_aleatoria = rand() % id_counter ; 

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
    int evento = rand() % 7;
    int opcion;
    int riesgo;

    switch (evento) {
    case 0:
        system("cls");
        std::cout << "\nUn hombre aparece en la puerta del refugio, exhausto y herido. Dice saber donde hay comida…\n";
        setColorConsole(9);
        std::cout << "Opcion 1. ";
        setColorConsole(7);
        std::cout << "Aceptarlo -> +1 persona, riesgo de traicion\n";
        setColorConsole(9);
        std::cout << "Opcion 2. ";
        setColorConsole(7);
        std::cout << "Rechazarlo -> nada pasa, pero pierdes oportunidad\n";
        setColorConsole(9);
        std::cout << "Opcion 3. ";
        setColorConsole(7);
        std::cout << "Ayudar sin dejar entrar -> pierdes medicina\n";
        std::cin >> opcion;
        riesgo = rand() % 2;

        switch (opcion) {
        case 1:
            if (riesgo == 1) {
                encontrar_persona();
                std::cout << "\n\nHas aceptado al hombre en el refugio. Ahora tienes una nueva persona: ";
                SetConsoleTextAttribute(h, 5);
                std::cout << personas[id_counter].nombre << "\n\n";
                SetConsoleTextAttribute(h, 7);
                total_personas += 1;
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
        std::cout << "\nUn grupo de personas se acerca al refugio. Podrias reforzar las defensas, pero eso consumiria recursos.\n";
        setColorConsole(9);
        std::cout << "Opcion 1. ";
        setColorConsole(7);
        std::cout << "Reforzar defensas -> pierdes recursos pero reduces riesgo de ataque\n";
        setColorConsole(9);
        std::cout << "Opcion 2. ";
        setColorConsole(7);
        std::cout << "No hacer nada -> riesgo de ataque mayor\n";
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

    case 3:
        system("cls");
        std::cout << "\nUn hombre se acerca al refugio para pedir medicinas.";
        setColorConsole(9);
        std::cout << "Opcion 1. ";
        setColorConsole(7);
        std::cout << "Dar medicinas -> pierdes medicina\n";
        setColorConsole(9);
        std::cout << "Opcion 2. ";
        setColorConsole(7);
        std::cout << "Rechazar\n";
        std::cin >> opcion;

        switch (opcion) {
        case 1:
            if (recursos.medicina >= 10) {
                recursos.medicina -= 10;
                std::cout << "Has dado medicinas al hombre. Has perdido ";
                SetConsoleTextAttribute(h, 12);
                std::cout << "10 ";
                SetConsoleTextAttribute(h, 7);
                std::cout << "de medicina.\n";
                std::cout << "El hombre te agradece y se une al refugio.\n";
                encontrar_persona();
            }
            else {
                std::cout << "No tienes suficiente medicina para darle al hombre.\n";
            }
            break;
        case 2:
            std::cout << "Has rechazado al hombre.\n";
            break;
        default:
            std::cout << "Opcion no valida.\n";
            break;
        }

        system("pause");
        system("cls");
        break;

    case 4:
        system("cls");
		setColorConsole(14);
        std::cout << "\nUn miembro del refugio ha encontrado un lugar cercano con recursos, pero podria ser peligroso ir.\n\n";
		setColorConsole(7);
        setColorConsole(9);
        std::cout << "Opcion 1. ";
        setColorConsole(7);
        std::cout << "Enviar a alguien -> posibilidad de conseguir recursos pero riesgo de perder a la persona\n";
        setColorConsole(9);
        std::cout << "Opcion 2. ";
        setColorConsole(7);
        std::cout << "No enviar a nadie\n\n";
        std::cin >> opcion;

        switch (opcion) {
        case 1:
            riesgo = rand() % 2;
            if (riesgo == 1) {
                recursos.comida += 50;
                recursos.agua += 35;
				setColorConsole(10);
                std::cout << "La persona ha regresado con recursos!\n";
				setColorConsole(7);
                std::cout << "Has ganado ";
                SetConsoleTextAttribute(h, 10);
                std::cout << "50 ";
                SetConsoleTextAttribute(h, 7);
                std::cout << "de comida y ";
                SetConsoleTextAttribute(h, 10);
                std::cout << "35 ";
                SetConsoleTextAttribute(h, 7);
                std::cout << "de agua.\n";
            }
            else {
                int persona_perdida = rand() % id_counter;
                while (personas[persona_perdida].estado == 0) {
                    persona_perdida = rand() % id_counter;
                }
                std::cout << "La persona enviada no ha regresado...\n";
                std::cout << "Has perdido a ";
                SetConsoleTextAttribute(h, 5);
                std::cout << personas[persona_perdida].nombre << "\n";
                SetConsoleTextAttribute(h, 7);
                personas[persona_perdida].estado = 0;
                total_personas -= 1;
            }
            break;
        case 2:
            std::cout << "No has enviado a nadie. Nada ha cambiado.\n";
            break;
        default:
            std::cout << "Opcion no valida. No ha ocurrido nada.\n";
            break;
        }

        system("pause");
        system("cls");
        break;

    case 5:
        system("cls");
		setColorConsole(14);
        std::cout << "\nUn grupo de saqueadores se acerca al refugio.\n\n";
		setColorConsole(7);
		system("pause");
        if (riesgo_ataque >= 2) {
            if (recursos.armas >= 10) {
				setColorConsole(10);
                std::cout << "\nGracias a tus defensas, has logrado repeler el ataque de los saqueadores.\n";
				setColorConsole(7);
                recursos.armas -= 10;
                std::cout << "Has perdido ";
                SetConsoleTextAttribute(h, 12);
                std::cout << "10 ";
                SetConsoleTextAttribute(h, 7);
                std::cout << "de armas en la defensa.\n";
                setColorConsole(7);
                defensas_exitosas += 1;
            }
            else {
                std::cout << "El refugio ha sido atacado por los saqueadores!\n";
                std::cout << "Has perdido recursos en el ataque.\n";
                recursos.comida -= 30;
                recursos.agua -= 20;
                recursos.armas -= 10;
                setColorConsole(12);
                std::cout << "Comida -30, Agua -20, Armas -10\n";
                setColorConsole(7);
                riesgo_ataque = 1; // resetear riesgo
            }
        }
        else {
            std::cout << "\n\nLos saqueadores han decidido no atacar el refugio esta vez.\n\n";
            riesgo_ataque += 1;
        }

        system("pause");
        system("cls");
        break;
    case 6:
        system("cls");
        std::cout << "\nUna tormenta se acerca al refugio. Podrias reforzar el techo, pero eso consumiria recursos.\n";
        setColorConsole(9);
        std::cout << "Opcion 1. ";
        setColorConsole(7);
        std::cout << "Reforzar techo -> pierdes recursos pero evitas daños\n";
        setColorConsole(9);
        std::cout << "Opcion 2. ";
        setColorConsole(7);
        std::cout << "No hacer nada -> riesgo de daños por la tormenta\n";
        std::cin >> opcion;
        switch (opcion) {
        case 1:
            recursos.agua -= 10;
            recursos.comida -= 10;
            std::cout << "Has reforzado el techo del refugio. Has perdido ";
            SetConsoleTextAttribute(h, 12);
            std::cout << "10 ";
            SetConsoleTextAttribute(h, 7);
            std::cout << "de comida y ";
            SetConsoleTextAttribute(h, 12);
            std::cout << "10 ";
            SetConsoleTextAttribute(h, 7);
            std::cout << "de agua.\n";
			std::cout << "\nEn medio de la tormenta unas personas se han acercado ha refugiarse y se han quedado en el refugio.\n";
			system("pause");
			system("cls");
			encontrar_persona();
			encontrar_persona();
			encontrar_persona();
            break;
        case 2:
            std::cout << "No has hecho nada para reforzar el techo. La tormenta ha causado daños.\n";
            recursos.comida -= 20;
            recursos.agua -= 15;
			recursos.armas -= 20;
            std::cout << "Has perdido ";
            SetConsoleTextAttribute(h, 12);
            std::cout << "20 ";
            SetConsoleTextAttribute(h, 7);
            std::cout << "de comida, ";
            SetConsoleTextAttribute(h, 12);
            std::cout << "20 ";
            SetConsoleTextAttribute(h, 7);
            std::cout << "armas y ";
            SetConsoleTextAttribute(h, 12);
            std::cout << "15 ";
            SetConsoleTextAttribute(h, 7);
            std::cout << "de agua debido a los daños.\n";
            break;
        default:
            std::cout << "Opcion no valida. No ha ocurrido nada.\n";
            break;
        }
        system("pause");
        system("cls");
		break;

    default:
        std::cout << "No ha ocurrido ningun evento.\n";
        break;
    }
}


void evento_aleatorio() {
	int evento = rand() % 8;
	switch (evento) {
	case 0:
		evento_enfermedad();
		break;
	case 1:
	case 2:
	case 3:
	case 4:
	case 5:
	case 6:
	case 7:
        evento_decision();
		break;
	}
}
