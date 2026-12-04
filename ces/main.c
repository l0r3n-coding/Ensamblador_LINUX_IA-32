
#include <stdio.h>

// MÓDULOS DE SEGUNDA ETAPA
#include "archivador.h"
#include "lexer.h"

int main(int argc, char *argv[])
{
	if (argc<2){
		printf("Error, faltan argumentos.\nUso: %s <archivo.asm>\n", argv[0]);
		/* Explicación intuitiva de como utilizar bien el programa mostrando lo que
			el usuario escribió y lo que le falta :3 */
		return -1; 
	}

	// Paso 1. Modulo de lectura del archivo
	int total_lineas = 0;
	char **lineas = leer_archivo(argv[1], &total_lineas);		// Leemos las lineas del archivo
		if (lineas == NULL && total_lineas == -1) {				// Si no hubieron lineas a leer (Archivo vacío)
			perror("No hubieron líneas. Posible archivo vacío.");
			return -1;
		}	
		// Para este punto tenemos las lineas y la cantidad a la mano. Se envian al lexer


	// Paso 2. Modulo léxico
	int total_tokens = 0;
    Token *tokens = analizar_lineas(lineas, total_lineas, &total_tokens);	// Se analizan las líneas con el lexer
    	if (tokens == NULL && total_tokens == -1) {							// Si no hubieron tokens
    		perror("Error en los tokens.");
        	liberar_lineas(lineas, total_lineas);							// Para esto se dejó el prototipo en el header
        	return -1;
    	}
	imprimir_tokens(tokens, total_tokens);				// Imprimimos tokens para corroborar

	///// INTEGRACIÓN DE LOS DEMÁS MÓDULOS ///////

	// Liberamos lo utilizado (Puede ser entre modulos o al final, se debe de ver después)
    liberar_tokens(tokens, total_tokens);
    liberar_lineas(lineas, total_lineas);

	return 0;
}